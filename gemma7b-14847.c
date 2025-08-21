//Gemma-7B DATASET v1.0 Category: Time Travel Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct TimeTravel {
  int year;
  int month;
  int day;
  int hour;
  int minute;
  int second;
};

void TimeTravel_Init(struct TimeTravel *tt, int year, int month, int day, int hour, int minute, int second) {
  tt->year = year;
  tt->month = month;
  tt->day = day;
  tt->hour = hour;
  tt->minute = minute;
  tt->second = second;
}

int TimeTravel_GetYear(struct TimeTravel *tt) {
  return tt->year;
}

int TimeTravel_GetMonth(struct TimeTravel *tt) {
  return tt->month;
}

int TimeTravel_GetDay(struct TimeTravel *tt) {
  return tt->day;
}

int TimeTravel_GetHour(struct TimeTravel *tt) {
  return tt->hour;
}

int TimeTravel_GetMinute(struct TimeTravel *tt) {
  return tt->minute;
}

int TimeTravel_GetSecond(struct TimeTravel *tt) {
  return tt->second;
}

int TimeTravel_Compare(struct TimeTravel *tt1, struct TimeTravel *tt2) {
  if (tt1->year != tt2->year) {
    return 1;
  }
  if (tt1->month != tt2->month) {
    return 1;
  }
  if (tt1->day != tt2->day) {
    return 1;
  }
  if (tt1->hour != tt2->hour) {
    return 1;
  }
  if (tt1->minute != tt2->minute) {
    return 1;
  }
  if (tt1->second != tt2->second) {
    return 1;
  }
  return 0;
}

int main() {
  struct TimeTravel tt1;
  TimeTravel_Init(&tt1, 2023, 4, 2, 12, 30, 0);

  struct TimeTravel tt2;
  TimeTravel_Init(&tt2, 2023, 4, 2, 13, 0, 0);

  if (TimeTravel_Compare(&tt1, &tt2) == 0) {
    printf("The two times are the same.\n");
  } else {
    printf("The two times are not the same.\n");
  }

  return 0;
}