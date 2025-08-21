//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define DAYS_IN_MONTH 31
#define DAYS_IN_YEAR 365
#define LEAP_YEAR 366
#define MONTHS_IN_YEAR 12

struct Date {
  int day;
  int month;
  int year;
};

int is_leap_year(int year) {
  return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int days_in_month(int month, int year) {
  if (month == 2 && is_leap_year(year)) {
    return 29;
  } else {
    return DAYS_IN_MONTH;
  }
}

struct Date add_days(struct Date date, int days) {
  date.day += days;
  while (date.day > days_in_month(date.month, date.year)) {
    date.day -= days_in_month(date.month, date.year);
    date.month++;
    if (date.month > MONTHS_IN_YEAR) {
      date.month = 1;
      date.year++;
    }
  }
  return date;
}

struct Date subtract_days(struct Date date, int days) {
  date.day -= days;
  while (date.day <= 0) {
    date.month--;
    if (date.month <= 0) {
      date.month = MONTHS_IN_YEAR;
      date.year--;
    }
    date.day += days_in_month(date.month, date.year);
  }
  return date;
}

int days_between(struct Date date1, struct Date date2) {
  int days = 0;
  while (date1.year != date2.year || date1.month != date2.month || date1.day != date2.day) {
    date1 = add_days(date1, 1);
    days++;
  }
  return days;
}

int main() {
  struct Date date1 = {1, 1, 2020};
  struct Date date2 = {31, 12, 2020};
  int days = days_between(date1, date2);
  printf("%d days between %d-%d-%d and %d-%d-%d\n", days, date1.day, date1.month, date1.year, date2.day, date2.month, date2.year);
  return 0;
}