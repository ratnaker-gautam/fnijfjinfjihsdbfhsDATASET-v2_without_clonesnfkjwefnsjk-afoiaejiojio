//Gemma-7B DATASET v1.0 Category: Natural Language Date Converter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATE_LEN 20

typedef struct Date {
  int year;
  int month;
  int day;
} Date;

Date parse_date(char *date_str) {
  Date date;
  char *month_str, *day_str;
  int month_num, day_num;

  date.year = atoi(strtok(date_str, "-"));
  month_str = strtok(NULL, "-");
  month_num = atoi(month_str);
  switch (month_num) {
    case 1:
      date.month = 1;
      break;
    case 2:
      date.month = 2;
      break;
    case 3:
      date.month = 3;
      break;
    case 4:
      date.month = 4;
      break;
    case 5:
      date.month = 5;
      break;
    case 6:
      date.month = 6;
      break;
    case 7:
      date.month = 7;
      break;
    case 8:
      date.month = 8;
      break;
    case 9:
      date.month = 9;
      break;
    case 10:
      date.month = 10;
      break;
    case 11:
      date.month = 11;
      break;
    case 12:
      date.month = 12;
      break;
    default:
      date.month = -1;
  }

  day_str = strtok(NULL, "-");
  day_num = atoi(day_str);
  date.day = day_num;

  return date;
}

int main() {
  char date_str[] = "1991-02-01";
  Date date = parse_date(date_str);

  if (date.month == -1) {
    printf("Error parsing date\n");
  } else {
    printf("Date: %d-%d-%d\n", date.year, date.month, date.day);
  }

  return 0;
}