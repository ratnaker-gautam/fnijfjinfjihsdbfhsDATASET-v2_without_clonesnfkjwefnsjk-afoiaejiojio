//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: futuristic
#include <stdio.h>
#include <math.h>

#define FTL_UNIT 2.99792458e8

void cosmic_unit_converter(double value, char from_unit, char to_unit) {
  double conversion_factor;
  switch (from_unit) {
    case 'y':
      conversion_factor = 1e-24;
      break;
    case 'a':
      conversion_factor = 1e-16;
      break;
    case 'g':
      conversion_factor = 1e-12;
      break;
    case 't':
      conversion_factor = 1e-6;
      break;
    case 's':
      conversion_factor = 1e-3;
      break;
    default:
      printf("Invalid unit.\n");
      return;
  }

  switch (to_unit) {
    case 'y':
      conversion_factor = 1e24;
      break;
    case 'a':
      conversion_factor = 1e16;
      break;
    case 'g':
      conversion_factor = 1e12;
      break;
    case 't':
      conversion_factor = 1e6;
      break;
    case 's':
      conversion_factor = 1e3;
      break;
    default:
      printf("Invalid unit.\n");
      return;
  }

  double converted_value = value * conversion_factor;
  printf("%f %s converted to %f %s is %f.\n", value, from_unit, to_unit, converted_value, converted_value);
}

int main() {
  cosmic_unit_converter(10, 'g', 'a');
  cosmic_unit_converter(100, 's', 'y');
  cosmic_unit_converter(1e10, 't', 'g');
  return 0;
}