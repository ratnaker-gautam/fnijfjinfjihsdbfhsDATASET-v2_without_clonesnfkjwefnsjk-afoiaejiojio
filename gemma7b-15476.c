//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: expert-level
#include <stdio.h>
#include <math.h>

void convert_unit(double value, char from_unit, char to_unit) {
  double conversion_factor = 0.0;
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
    case 'min':
      conversion_factor = 60;
      break;
  }

  switch (to_unit) {
    case 'm':
      conversion_factor = 0.001;
      break;
    case 'kg':
      conversion_factor = 0.001;
      break;
    case 'L':
      conversion_factor = 0.001;
      break;
    case 'g':
      conversion_factor = 0.001;
      break;
    case 'h':
      conversion_factor = 1/24;
      break;
    case 'min':
      conversion_factor = 1/60;
      break;
  }

  double converted_value = value * conversion_factor;

  printf("%f %s converted to %f %s is %f", value, from_unit, to_unit, converted_value);
}

int main() {
  convert_unit(10, 'kg', 'g');
  convert_unit(24, 'h', 'min');
  convert_unit(100, 'L', 'ml');

  return 0;
}