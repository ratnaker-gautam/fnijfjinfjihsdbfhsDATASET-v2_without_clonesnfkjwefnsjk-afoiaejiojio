//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: immersive
#include <stdio.h>
#include <math.h>

void main()
{
  int choice, unit_from, unit_to;
  float value, converted_value;

  printf("Welcome to the Ultimate Unit Converter!\n");
  printf("Please select the unit you want to convert from:\n");
  printf("1. Meters\n");
  printf("2. Kilometers\n");
  printf("3. Miles\n");

  scanf("%d", &unit_from);

  printf("Please select the unit you want to convert to:\n");
  printf("1. Meters\n");
  printf("2. Kilometers\n");
  printf("3. Miles\n");

  scanf("%d", &unit_to);

  printf("Please enter the value you want to convert:** ");
  scanf("%f", &value);

  switch (unit_from)
  {
    case 1:
      switch (unit_to)
      {
        case 1:
          converted_value = value;
          break;
        case 2:
          converted_value = value * 1000;
          break;
        case 3:
          converted_value = value * 1.613;
          break;
      }
      break;
    case 2:
      switch (unit_to)
      {
        case 1:
          converted_value = value / 1000;
          break;
        case 2:
          converted_value = value;
          break;
        case 3:
          converted_value = value * 1.613;
          break;
      }
      break;
    case 3:
      switch (unit_to)
      {
        case 1:
          converted_value = value * 0.6213;
          break;
        case 2:
          converted_value = value * 0.6213;
          break;
        case 3:
          converted_value = value;
          break;
      }
      break;
  }

  printf("The converted value is: %.2f %s", converted_value, unit_to);

  return 0;
}