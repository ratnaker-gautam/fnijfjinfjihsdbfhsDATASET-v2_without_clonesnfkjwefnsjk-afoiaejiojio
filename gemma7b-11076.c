//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: interoperable
#include <stdio.h>
#include <math.h>

double convert_unit(double value, int from_unit, int to_unit) {
  switch (from_unit) {
    case 0:
      switch (to_unit) {
        case 0:
          return value;
        case 1:
          return value * 1000;
        case 2:
          return value * 1000000;
      }
    case 1:
      switch (to_unit) {
        case 0:
          return value / 1000;
        case 1:
          return value;
        case 2:
          return value * 1000;
      }
    case 2:
      switch (to_unit) {
        case 0:
          return value / 1000000;
        case 1:
          return value / 1000;
        case 2:
          return value;
      }
  }

  return -1;
}

int main() {
  double value = 10;
  int from_unit = 0;
  int to_unit = 2;

  double converted_value = convert_unit(value, from_unit, to_unit);

  if (converted_value != -1) {
    printf("Converted value: %.2lf\n", converted_value);
  } else {
    printf("Error converting units.\n");
  }

  return 0;
}