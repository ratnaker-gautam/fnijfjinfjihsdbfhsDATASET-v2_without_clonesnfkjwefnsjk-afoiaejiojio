//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: future-proof
#include <stdio.h>
#include <math.h>

double convert_unit(double value, char from_unit, char to_unit) {
  double conversion_factor = 1;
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
  }

  switch (to_unit) {
    case 'm':
      conversion_factor = 1 / 1000;
      break;
    case 'kg':
      conversion_factor = 1 / 1000;
      break;
    case 'L':
      conversion_factor = 1 / 1000;
      break;
    case 'g':
      conversion_factor = 1 / 1000;
      break;
    case 'h':
      conversion_factor = 1 / 24;
      break;
  }

  return value * conversion_factor;
}

int main() {
  double value = 10;
  char from_unit = 'kg';
  char to_unit = 'm';

  double converted_value = convert_unit(value, from_unit, to_unit);

  printf("Converted value: %.2lf %s", converted_value, to_unit);

  return 0;
}