//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

int main() {
  int choice;
  float value;
  char unit_from, unit_to;

  printf("Welcome to the Unit Converter!\n");
  printf("Please select an option:\n");
  printf("1. Convert meters to kilometers\n");
  printf("2. Convert liters to gallons\n");
  printf("3. Convert kilograms to pounds\n");
  printf("4. Convert degrees to radians\n");

  scanf("%d", &choice);

  switch (choice) {
    case 1:
      printf("Enter the value in meters:");
      scanf("%f", &value);
      unit_from = 'm';
      unit_to = 'km';
      value *= 1000;
      break;
    case 2:
      printf("Enter the value in liters:");
      scanf("%f", &value);
      unit_from = 'l';
      unit_to = 'gal';
      value *= 1.05669;
      break;
    case 3:
      printf("Enter the value in kilograms:");
      scanf("%f", &value);
      unit_from = 'kg';
      unit_to = 'lb';
      value *= 2.20462;
      break;
    case 4:
      printf("Enter the value in degrees:");
      scanf("%f", &value);
      unit_from = '°';
      unit_to = 'rad';
      value *= PI / 180;
      break;
    default:
      printf("Invalid input.\n");
  }

  printf("The converted value is: %.2f %s.\n", value, unit_to);

  return 0;
}