//Gemma-7B DATASET v1.0 Category: Natural Language Date Converter ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DATE_LEN 256

typedef struct Date {
  int year;
  int month;
  int day;
} Date;

Date parse_date(char *date_str) {
  Date date;
  char *year_str, *month_str, *day_str;
  int year, month, day;

  year_str = strchr(date_str, '-') ? strchr(date_str, '-') : strchr(date_str, '/');
  month_str = strchr(year_str, '-') ? strchr(year_str, '-') : strchr(year_str, '/');
  day_str = strchr(month_str, '-') ? strchr(month_str, '-') : strchr(month_str, '/');

  year = atoi(year_str);
  month = atoi(month_str);
  day = atoi(day_str);

  date.year = year;
  date.month = month;
  date.day = day;

  return date;
}

char *format_date(Date date) {
  char *date_str = malloc(MAX_DATE_LEN);

  sprintf(date_str, "%d-%d-%d", date.year, date.month, date.day);

  return date_str;
}

int main() {
  Date date = parse_date("2023-08-15");
  char *formatted_date = format_date(date);

  printf("The formatted date is: %s\n", formatted_date);

  free(formatted_date);

  return 0;
}