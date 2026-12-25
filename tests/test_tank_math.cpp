// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include "../firmware/tank_sensor/tank_math.h"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)
static bool near(float a, float b, float by) { return std::fabs(a - b) <= by; }

int main() {
  CHECK(near(tank::echoToMm(5831, 20.0f), 1000.0f, 3.0f));
  CHECK(tank::echoToMm(5831, 50.0f) > 1040.0f);

  uint16_t a[] = {810, 4000, 812, 811, 220};
  CHECK(tank::median(a, 5) == 811);
  CHECK(tank::median(a, 0) == tank::kNoEcho);

  CHECK(near(tank::levelPercent(800, 1300, 300), 50.0f, 0.01f));
  CHECK(tank::levelPercent(200, 1300, 300) == 100.0f);
  CHECK(tank::levelPercent(1500, 1300, 300) == 0.0f);
  CHECK(tank::levelPercent(tank::kNoEcho, 1300, 300) < 0);
  CHECK(tank::levelPercent(800, 300, 300) < 0);

  std::printf(failures ? "%d checks failed\n" : "Tank arithmetic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
