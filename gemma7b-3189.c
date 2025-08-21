//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: scientific
#include <stdio.h>
#include <math.h>

void unit_converter(double value, char from_unit, char to_unit) {
  double conversion_factor;
  switch (from_unit) {
    case 'm':
      conversion_factor = 1000;
      break;
    case 'kg':
      conversion_factor = 1000;
      break;
    case 'L':
      conversion_factor = 1000;
      break;
    case 'g':
      conversion_factor = 1000;
      break;
    case 'h':
      conversion_factor = 24;
      break;
    case 's':
      conversion_factor = 60;
      break;
  }

  switch (to_unit) {
    case 'm':
      conversion_factor = 1;
      break;
    case 'kg':
      conversion_factor = 1000;
      break;
    case 'L':
      conversion_factor = 1000;
      break;
    case 'g':
      conversion_factor = 1000;
      break;
    case 'h':
      conversion_factor = 1/24;
      break;
    case 's':
      conversion_factor = 1/60;
      break;
  }

  double converted_value = value * conversion_factor;
  printf("%f %s converted to %f %s is %f.\n", value, from_unit, to_unit, converted_value, converted_value);
}

int main() {
  unit_converter(10, 'kg', 'g');
  unit_converter(20, 'h', 's');
  unit_converter(30, 'L', 'm');
  return 0;
}