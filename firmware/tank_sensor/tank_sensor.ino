// Solar tank level sensor: Seeed XIAO nRF52840 + Wio-SX1262 + waterproof ultrasonic board.
// Measures the distance to the water and works out the level. Sleeping, radio, LoRaWAN and
// settings are in sensor_node.h, which every sensor product shares.
#include "sensor_node.h"
#include "tank_math.h"

// Ultrasonic probe. An A02YYUW has its RX on D6 and its TX on D7
constexpr uint8_t PIN_SENSOR_POWER = D0;  // PNP transistor: LOW switches the probe on
constexpr uint8_t PIN_SENSOR_TRIGGER = D6;
constexpr uint8_t PIN_SENSOR_ECHO = D7;

void sensorPower(bool on) {
  if (on) {
    digitalWrite(PIN_SENSOR_POWER, LOW);
  } else {
    // Hold no pin HIGH, or current would leak into the unpowered probe.
    pinMode(PIN_SENSOR_TRIGGER, INPUT);
    pinMode(PIN_SENSOR_ECHO, INPUT);
    digitalWrite(PIN_SENSOR_POWER, HIGH);
  }
}

bool isUsable(uint32_t mm) { return mm >= SENSOR_NEAREST_MM && mm <= SENSOR_FARTHEST_MM; }

#if SENSOR_SENDS_SERIAL
size_t takeReadings(uint16_t* out, size_t wanted, float) {
  size_t count = 0, heard = 0;
  Serial1.begin(9600);  // holds D6 high, and then the probe sends its steadier, filtered values
  const uint32_t start = millis();
  uint8_t frame[4];
  size_t have = 0;
  while (count < wanted && millis() - start < 3500) {
    if (!Serial1.available()) {
      delay(5);
      continue;
    }
    frame[have++] = Serial1.read();
    if (frame[0] != 0xFF) have = 0;
    if (have < 4) continue;
    have = 0;
    if (static_cast<uint8_t>(frame[0] + frame[1] + frame[2]) != frame[3]) continue;
    const uint16_t mm = (frame[1] << 8) | frame[2];
    // The first reading after power-up may be wrong, so it is dropped.
    if (heard++ > 0 && isUsable(mm)) out[count++] = mm;
  }
  Serial1.end();
  return count;
}
#else
size_t takeReadings(uint16_t* out, size_t wanted, float airC) {
  pinMode(PIN_SENSOR_TRIGGER, OUTPUT);
  digitalWrite(PIN_SENSOR_TRIGGER, LOW);
  delay(300);  // let the board start up
  size_t count = 0;
  for (size_t attempt = 0; attempt < wanted + 4 && count < wanted; attempt++) {
    digitalWrite(PIN_SENSOR_TRIGGER, HIGH);
    delayMicroseconds(20);
    digitalWrite(PIN_SENSOR_TRIGGER, LOW);
    const uint32_t echoUs = pulseIn(PIN_SENSOR_ECHO, HIGH, 60000);
    const float mm = tank::echoToMm(echoUs, airC);
    // The first ping after power-up is often wrong, so it is dropped.
    if (attempt > 0 && echoUs > 0 && isUsable(static_cast<uint32_t>(mm))) out[count++] = static_cast<uint16_t>(mm + 0.5f);
    delay(70);  // let old echoes die away inside the tank
  }
  return count;
}
#endif

uint16_t measureDistance(float airC) {
  uint16_t readings[7];
  sensorPower(true);
  const size_t count = takeReadings(readings, 7, airC);
  sensorPower(false);
  return count < 3 ? tank::kNoEcho : tank::median(readings, count);
}

void prepareSensor() {
  digitalWrite(PIN_SENSOR_POWER, HIGH);
  pinMode(PIN_SENSOR_POWER, OUTPUT);
  sensorPower(false);
}

void measure(sensorlink::Report& report, float chipC) {
  const uint16_t distanceMm = measureDistance(chipC);
  const float percent = tank::levelPercent(distanceMm, setting(sensorlink::kEmptyMm), setting(sensorlink::kFullMm));
  if (percent >= 0) {
    report.values.add(sensorlink::kLevel, lroundf(percent * 10));
    report.values.add(sensorlink::kVolume, lroundf(percent / 100 * setting(sensorlink::kCapacityLitres)));
  }
  if (distanceMm != tank::kNoEcho) report.values.add(sensorlink::kDistance, distanceMm);
  report.values.add(sensorlink::kTemperature, lroundf(chipC * 10));
}

void setup() { beginNode(); }
void loop() { runNode(); }
