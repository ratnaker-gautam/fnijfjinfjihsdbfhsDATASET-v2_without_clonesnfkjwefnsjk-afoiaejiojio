//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: invasive
#include <stdio.h>
#include <math.h>

void inv_unit_converter(double value, char from_unit, char to_unit) {
  double conversion_factor = 0;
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
    case 'l':
      conversion_factor = 1000;
      break;
    case 'a':
      conversion_factor = 3.6;
      break;
  }

  switch (to_unit) {
    case 'm':
      conversion_factor = 1 / conversion_factor;
      break;
    case 'kg':
      conversion_factor = 1 / conversion_factor;
      break;
    case 'g':
      conversion_factor = 1 / conversion_factor;
      break;
    case 'l':
      conversion_factor = 1 / conversion_factor;
      break;
    case 'a':
      conversion_factor = 3.6 * conversion_factor;
      break;
  }

  double converted_value = value * conversion_factor;

  printf("%f %s converted to %f %s is %f\n", value, from_unit, to_unit, converted_value);
}

int main() {
  inv_unit_converter(10, 'kg', 'g');
  inv_unit_converter(20, 'a', 'm');
  inv_unit_converter(30, 'l', 'kg');

  return 0;
}