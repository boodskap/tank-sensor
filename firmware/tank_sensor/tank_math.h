// Arithmetic of the tank sensor. It uses no Arduino code, so it can also be tested on a computer.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>

namespace tank {

constexpr uint16_t kNoEcho = 0xFFFF;

// Echo time to distance. Sound is about 6% faster at 50 °C than at 15 °C,
// so the air temperature matters.
inline float echoToMm(uint32_t echoUs, float airC) {
  const float metresPerSecond = 331.3f * sqrtf(1.0f + airC / 273.15f);
  return echoUs * metresPerSecond / 2000.0f;
}

// Middle value of a short list, which it sorts in place. Ignores stray echoes.
inline uint16_t median(uint16_t* values, size_t count) {
  if (count == 0) return kNoEcho;
  for (size_t i = 1; i < count; i++) {
    const uint16_t v = values[i];
    size_t j = i;
    for (; j > 0 && values[j - 1] > v; j--) values[j] = values[j - 1];
    values[j] = v;
  }
  return values[count / 2];
}

// Level from 0 to 100%, or a negative number if it cannot be worked out.
// emptyMm and fullMm are the distances from the sensor face to the water
// when the tank is empty and full. Correct for upright tanks of even width.
inline float levelPercent(uint16_t distanceMm, int32_t emptyMm, int32_t fullMm) {
  if (distanceMm == kNoEcho || emptyMm <= fullMm) return -1.0f;
  const float p = 100.0f * (static_cast<float>(emptyMm) - distanceMm) / (emptyMm - fullMm);
  return p < 0 ? 0.0f : (p > 100 ? 100.0f : p);
}

}  // namespace tank
