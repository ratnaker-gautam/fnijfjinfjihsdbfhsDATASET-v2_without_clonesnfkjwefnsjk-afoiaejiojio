//Gemma-7B DATASET v1.0 Category: Natural Language Date Converter ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DATE_LEN 20

typedef struct Date {
  int day;
  int month;
  int year;
} Date;

Date parse_date(char *date_str) {
  Date date;
  char *month_str, *day_str, *year_str;
  int month_num, day_num, year_num;

  month_str = strtok(date_str, "-");
  day_str = strtok(month_str, "-");
  year_str = strtok(day_str, "-");

  month_num = atoi(month_str);
  day_num = atoi(day_str);
  year_num = atoi(year_str);

  date.day = day_num;
  date.month = month_num;
  date.year = year_num;

  return date;
}

void print_date(Date date) {
  char *month_str;

  switch (date.month) {
    case 1:
      month_str = "January";
      break;
    case 2:
      month_str = "February";
      break;
    case 3:
      month_str = "March";
      break;
    case 4:
      month_str = "April";
      break;
    case 5:
      month_str = "May";
      break;
    case 6:
      month_str = "June";
      break;
    case 7:
      month_str = "July";
      break;
    case 8:
      month_str = "August";
      break;
    case 9:
      month_str = "September";
      break;
    case 10:
      month_str = "October";
      break;
    case 11:
      month_str = "November";
      break;
    case 12:
      month_str = "December";
      break;
  }

  printf("%d %s %d, %d", date.day, month_str, date.year, date.year);
}

int main() {
  char date_str[] = "01-02-2023";
  Date date = parse_date(date_str);
  print_date(date);

  return 0;
}