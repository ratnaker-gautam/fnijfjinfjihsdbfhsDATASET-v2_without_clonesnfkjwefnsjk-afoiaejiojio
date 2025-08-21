//Gemma-7B DATASET v1.0 Category: Natural Language Date Converter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

int main()
{
  char date_str[100];
  printf("Enter a date in the format YYYY-MM-DD: ");
  fgets(date_str, 100, stdin);

  int year, month, day;
  year = atoi(date_str);
  month = atoi(&date_str[5]);
  day = atoi(&date_str[8]);

  switch (month)
  {
    case 1:
      printf("The date is January %d, %d.\n", day, year);
      break;
    case 2:
      printf("The date is February %d, %d.\n", day, year);
      break;
    case 3:
      printf("The date is March %d, %d.\n", day, year);
      break;
    case 4:
      printf("The date is April %d, %d.\n", day, year);
      break;
    case 5:
      printf("The date is May %d, %d.\n", day, year);
      break;
    case 6:
      printf("The date is June %d, %d.\n", day, year);
      break;
    case 7:
      printf("The date is July %d, %d.\n", day, year);
      break;
    case 8:
      printf("The date is August %d, %d.\n", day, year);
      break;
    case 9:
      printf("The date is September %d, %d.\n", day, year);
      break;
    case 10:
      printf("The date is October %d, %d.\n", day, year);
      break;
    case 11:
      printf("The date is November %d, %d.\n", day, year);
      break;
    case 12:
      printf("The date is December %d, %d.\n", day, year);
      break;
  }

  return 0;
}