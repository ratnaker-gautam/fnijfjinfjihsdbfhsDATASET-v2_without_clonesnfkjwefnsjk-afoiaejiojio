//Gemma-7B DATASET v1.0 Category: Time Travel Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIM_DURATION 1000

typedef struct TimeTravelData {
  int year;
  int month;
  int day;
  int hour;
  int minute;
  int second;
} TimeTravelData;

TimeTravelData generateTimeTravelData() {
  TimeTravelData data;

  // Generate random year between 1900 and 2023
  data.year = rand() % 123 + 1900;

  // Generate random month between 1 and 12
  data.month = rand() % 12 + 1;

  // Generate random day between 1 and the number of days in the month
  data.day = rand() % getDaysInMonth(data.month, data.year) + 1;

  // Generate random hour between 0 and 23
  data.hour = rand() % 24;

  // Generate random minute between 0 and 59
  data.minute = rand() % 60;

  // Generate random second between 0 and 59
  data.second = rand() % 60;

  return data;
}

int getDaysInMonth(int month, int year) {
  int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

  return daysInMonth[month - 1] + (year % 400 == 0 && month == 2) ? 29 : daysInMonth[month - 1];
}

int main() {
  TimeTravelData data = generateTimeTravelData();

  // Print the time travel data
  printf("Year: %d\n", data.year);
  printf("Month: %d\n", data.month);
  printf("Day: %d\n", data.day);
  printf("Hour: %d\n", data.hour);
  printf("Minute: %d\n", data.minute);
  printf("Second: %d\n", data.second);

  return 0;
}