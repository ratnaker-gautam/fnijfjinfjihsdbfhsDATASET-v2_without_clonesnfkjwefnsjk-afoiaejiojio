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
  char *month_str;
  int month_num;

  // Extract year, month, and day from the date string
  date.year = atoi(strtok(date_str, "-"));
  month_str = strtok(NULL, "-");
  month_num = atoi(month_str);

  // Convert month number to month name
  switch (month_num) {
    case 1:
      date.month = "January";
      break;
    case 2:
      date.month = "February";
      break;
    case 3:
      date.month = "March";
      break;
    case 4:
      date.month = "April";
      break;
    case 5:
      date.month = "May";
      break;
    case 6:
      date.month = "June";
      break;
    case 7:
      date.month = "July";
      break;
    case 8:
      date.month = "August";
      break;
    case 9:
      date.month = "September";
      break;
    case 10:
      date.month = "October";
      break;
    case 11:
      date.month = "November";
      break;
    case 12:
      date.month = "December";
      break;
    default:
      date.month = "Invalid month";
  }

  date.day = atoi(strtok(NULL, "-"));

  return date;
}

int main() {
  char date_str[] = "1982-02-01";
  Date date = parse_date(date_str);

  printf("Date: %d-%s-%d\n", date.year, date.month, date.day);

  return 0;
}