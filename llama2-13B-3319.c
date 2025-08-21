//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to convert between units of measurement
void convert(double value, char from_unit, char to_unit) {
  switch (from_unit) {
    case 'm': // meters
      switch (to_unit) {
        case 'cm': // centimeters
          value *= 0.01;
          break;
        case 'km': // kilometers
          value /= 1000;
          break;
        default:
          printf("Invalid to unit: %c\n", to_unit);
          return;
      }
      break;
    case 'cm': // centimeters
      switch (to_unit) {
        case 'm': // meters
          value /= 0.01;
          break;
        case 'km': // kilometers
          value *= 1000;
          break;
        default:
          printf("Invalid to unit: %c\n", to_unit);
          return;
      }
      break;
    case 'km': // kilometers
      switch (to_unit) {
        case 'm': // meters
          value /= 1000;
          break;
        case 'cm': // centimeters
          value *= 1000;
          break;
        default:
          printf("Invalid to unit: %c\n", to_unit);
          return;
      }
      break;
    default:
      printf("Invalid from unit: %c\n", from_unit);
      return;
  }
  printf("Value in %s: %f\n", to_unit, value);
}

int main() {
  double value = 5.67; // initialize value
  char from_unit = 'm'; // initialize from unit
  char to_unit = 'cm'; // initialize to unit

  // Convert value from meters to centimeters
  convert(value, from_unit, to_unit);

  // Convert value from centimeters to kilometers
  convert(value, from_unit, 'km');

  // Convert value from kilometers to meters
  convert(value, 'km', from_unit);

  return 0;
}