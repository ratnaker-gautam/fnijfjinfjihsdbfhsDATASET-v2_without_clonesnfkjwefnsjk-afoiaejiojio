//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: dynamic
#include <stdio.h>
#include <math.h>

void convert_unit(float value, char from_unit, char to_unit) {
  float conversion_factor = 0;
  switch (from_unit) {
    case 'm':
      conversion_factor = 1000;
      break;
    case 'kg':
      conversion_factor = 1000;
      break;
    case 'g':
      conversion_factor = 1000;
      break;
    case 'L':
      conversion_factor = 1000;
      break;
    case 'h':
      conversion_factor = 24;
      break;
  }

  switch (to_unit) {
    case 'm':
      conversion_factor = 1;
      break;
    case 'kg':
      conversion_factor = 1000;
      break;
    case 'g':
      conversion_factor = 1000;
      break;
    case 'L':
      conversion_factor = 1000;
      break;
    case 'h':
      conversion_factor = 1 / 24;
      break;
  }

  float converted_value = value * conversion_factor;

  printf("%f %s converted to %f %s is %f\n", value, from_unit, to_unit, converted_value);
}

int main() {
  convert_unit(10, 'kg', 'g');
  convert_unit(20, 'h', 'm');
  convert_unit(30, 'L', 'g');

  return 0;
}