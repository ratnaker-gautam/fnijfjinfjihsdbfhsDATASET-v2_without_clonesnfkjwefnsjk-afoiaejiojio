//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: all-encompassing
#include <stdio.h>
#include <math.h>

void convert_unit(float value, char from_unit, char to_unit) {
  float factor = 1.0f;
  switch (from_unit) {
    case 'm':
      switch (to_unit) {
        case 'kg':
          factor = 1000.0f;
          break;
        case 'g':
          factor = 1000.0f;
          break;
        case 't':
          factor = 1000000.0f;
          break;
      }
      break;
    case 'kg':
      switch (to_unit) {
        case 'm':
          factor = 0.001f;
          break;
        case 'g':
          factor = 1000.0f;
          break;
        case 't':
          factor = 1000000.0f;
          break;
      }
      break;
    case 'g':
      switch (to_unit) {
        case 'm':
          factor = 0.001f;
          break;
        case 'kg':
          factor = 1000.0f;
          break;
        case 't':
          factor = 1000000.0f;
          break;
      }
      break;
    case 't':
      switch (to_unit) {
        case 'm':
          factor = 0.000001f;
          break;
        case 'kg':
          factor = 0.000001f;
          break;
        case 'g':
          factor = 0.000001f;
          break;
      }
      break;
  }

  value *= factor;

  printf("%f %s converted to %f %s is %f\n", value, from_unit, to_unit, factor, value * factor);
}

int main() {
  convert_unit(10.0f, 'm', 'kg');
  convert_unit(25.0f, 'kg', 'g');
  convert_unit(50.0f, 'g', 't');
  convert_unit(1000.0f, 't', 'm');

  return 0;
}