//Code Llama-13B DATASET v1.0 Category: Time Travel Simulator ; Style: synchronous
#include <stdio.h>
  #include <time.h>
  #include <stdlib.h>
  #include <stdbool.h>

  struct TimeTraveler {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
  };

  void printTime(struct TimeTraveler time) {
    printf("%04d-%02d-%02d %02d:%02d:%02d\n", time.year, time.month, time.day, time.hour, time.minute, time.second);
  }

  bool isLeapYear(int year) {
    if (year % 4 == 0) {
      if (year % 100 == 0) {
        if (year % 400 == 0) {
          return true;
        }
      } else {
        return true;
      }
    }
    return false;
  }

  int daysInMonth(int month, int year) {
    switch (month) {
      case 1: case 3: case 5: case 7: case 8: case 10: case 12:
        return 31;
      case 4: case 6: case 9: case 11:
        return 30;
      case 2:
        if (isLeapYear(year)) {
          return 29;
        } else {
          return 28;
        }
      default:
        printf("Invalid month\n");
        return 0;
    }
  }

  void advanceTime(struct TimeTraveler* time, int hours, int minutes, int seconds) {
    time->second += seconds;
    if (time->second >= 60) {
      time->minute++;
      time->second -= 60;
    }
    if (time->minute >= 60) {
      time->hour++;
      time->minute -= 60;
    }
    if (time->hour >= 24) {
      time->day++;
      time->hour -= 24;
    }
    if (time->day > daysInMonth(time->month, time->year)) {
      time->month++;
      time->day = 1;
    }
    if (time->month > 12) {
      time->year++;
      time->month = 1;
    }
  }

  int main() {
    struct TimeTraveler time = {2023, 2, 28, 0, 0, 0};
    printTime(time);
    advanceTime(&time, 24, 0, 0);
    printTime(time);
    advanceTime(&time, 0, 60, 0);
    printTime(time);
    advanceTime(&time, 0, 0, 60);
    printTime(time);
    advanceTime(&time, 1, 0, 0);
    printTime(time);
    advanceTime(&time, 0, 1, 0);
    printTime(time);
    advanceTime(&time, 0, 0, 1);
    printTime(time);
    return 0;
  }