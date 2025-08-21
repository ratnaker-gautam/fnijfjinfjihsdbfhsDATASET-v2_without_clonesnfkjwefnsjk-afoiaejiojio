//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: Ada Lovelace
#include <stdio.h>
#include <math.h>

void main()
{
  float num;
  int unit_from, unit_to;

  printf("Enter a number: ");
  scanf("%f", &num);

  printf("Enter the unit you want to convert from: ");
  scanf("%d", &unit_from);

  printf("Enter the unit you want to convert to: ");
  scanf("%d", &unit_to);

  switch (unit_from)
  {
    case 1:
      switch (unit_to)
      {
        case 2:
          printf("The converted number is: %.2f", num * 1000);
          break;
        case 3:
          printf("The converted number is: %.2f", num * 1000 * 1000);
          break;
      }
      break;
    case 2:
      switch (unit_to)
      {
        case 1:
          printf("The converted number is: %.2f", num / 1000);
          break;
        case 3:
          printf("The converted number is: %.2f", num / 1000 * 1000);
          break;
      }
      break;
    case 3:
      switch (unit_to)
      {
        case 1:
          printf("The converted number is: %.2f", num / 1000 * 1000);
          break;
        case 2:
          printf("The converted number is: %.2f", num / 1000);
          break;
      }
      break;
  }

  return 0;
}