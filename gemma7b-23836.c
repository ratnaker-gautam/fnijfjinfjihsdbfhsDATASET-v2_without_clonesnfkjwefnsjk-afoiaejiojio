//Gemma-7B DATASET v1.0 Category: Temperature Converter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

void main() {

  int choice = 0;
  float num = 0.0f;
  char unit = ' ';

  printf("Welcome to the Funky Temperature Converter!\n");
  printf("Please select an option:\n");
  printf("1. Fahrenheit to Celsius\n");
  printf("2. Celsius to Fahrenheit\n");
  printf("3. Kelvin to Fahrenheit\n");
  printf("4. Fahrenheit to Kelvin\n");

  scanf("%d", &choice);

  switch (choice) {
    case 1:
      printf("Enter the temperature in Fahrenheit:");
      scanf("%f", &num);
      unit = 'C';
      num = (num - 32) * 5 / 9;
      break;
    case 2:
      printf("Enter the temperature in Celsius:");
      scanf("%f", &num);
      unit = 'F';
      num = (num * 9 / 5) + 32;
      break;
    case 3:
      printf("Enter the temperature in Kelvin:");
      scanf("%f", &num);
      unit = 'F';
      num = (num - 273.15) * 1.8 + 32;
      break;
    case 4:
      printf("Enter the temperature in Fahrenheit:");
      scanf("%f", &num);
      unit = 'K';
      num = (num - 32) * 5 / 9 + 273.15;
      break;
    default:
      printf("Invalid choice.\n");
  }

  printf("The temperature is %f %c.\n", num, unit);

  return 0;
}