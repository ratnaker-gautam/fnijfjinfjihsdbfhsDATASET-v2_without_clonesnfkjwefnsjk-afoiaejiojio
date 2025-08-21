//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: recursive
#include <stdio.h>
#include <math.h>

void unit_converter(double value, char from_unit, char to_unit) {
  double conversion_factor;
  char units[20];

  switch (from_unit) {
    case 'm':
      conversion_factor = 1000;
      strcpy(units, "meters");
      break;
    case 'kg':
      conversion_factor = 1000;
      strcpy(units, "kilograms");
      break;
    case 'L':
      conversion_factor = 1000;
      strcpy(units, "liters");
      break;
    case 'g':
      conversion_factor = 1000;
      strcpy(units, "grams");
      break;
    case 'a':
      conversion_factor = 3.6;
      strcpy(units, "amperes");
      break;
    case 'V':
      conversion_factor = 1;
      strcpy(units, "volts");
      break;
  }

  switch (to_unit) {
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
    case 'a':
      conversion_factor = 3.6;
      break;
    case 'V':
      conversion_factor = 1;
      break;
  }

  double converted_value = value * conversion_factor;

  printf("%f %s converted to %f %s is %f", value, units, converted_value, to_unit, converted_value * conversion_factor);
  printf("\n");
}

int main() {
  unit_converter(10, 'kg', 'g');
  unit_converter(20, 'L', 'ml');
  unit_converter(30, 'a', 'V');
  return 0;
}