//Gemma-7B DATASET v1.0 Category: Natural Language Date Converter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>

#define MAX_DATE_LEN 20

typedef struct Date {
  int year;
  int month;
  int day;
  int hour;
  int minute;
  int second;
} Date;

int main() {
  setlocale(LC_ALL, "");

  char input_date[MAX_DATE_LEN];
  Date date_obj;

  printf("Enter the date in the format YYYY-MM-DD HH:MM:SS:");
  scanf("%s", input_date);

  if (parse_date(input_date, &date_obj) == 0) {
    print_date(date_obj);
  } else {
    printf("Error parsing the date.\n");
  }

  return 0;
}

int parse_date(char *date_str, Date *date_obj) {
  char *year_str, *month_str, *day_str, *hour_str, *minute_str, *second_str;
  int year, month, day, hour, minute, second;

  year_str = strchr(date_str, '-') - 4;
  month_str = strchr(year_str, '-') - 2;
  day_str = strchr(month_str, '-') - 2;
  hour_str = strchr(day_str, ':') + 1;
  minute_str = strchr(hour_str, ':') + 1;
  second_str = strchr(minute_str, ':') + 1;

  year = atoi(year_str);
  month = atoi(month_str);
  day = atoi(day_str);
  hour = atoi(hour_str);
  minute = atoi(minute_str);
  second = atoi(second_str);

  date_obj->year = year;
  date_obj->month = month;
  date_obj->day = day;
  date_obj->hour = hour;
  date_obj->minute = minute;
  date_obj->second = second;

  return 0;
}

void print_date(Date date_obj) {
  printf("Date: %d-%d-%d %d:%d:%d\n", date_obj.year, date_obj.month, date_obj.day, date_obj.hour, date_obj.minute, date_obj.second);
}