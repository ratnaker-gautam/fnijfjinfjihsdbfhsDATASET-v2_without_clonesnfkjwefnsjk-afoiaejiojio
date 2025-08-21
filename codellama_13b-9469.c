//Code Llama-13B DATASET v1.0 Category: Time Travel Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct TimeTraveler {
  int year;
  int month;
  int day;
  int hour;
  int minute;
  int second;
};

void print_current_time(struct TimeTraveler *traveler) {
  printf("Current time: %04d-%02d-%02d %02d:%02d:%02d\n",
    traveler->year, traveler->month, traveler->day,
    traveler->hour, traveler->minute, traveler->second);
}

void travel_back_in_time(struct TimeTraveler *traveler, int years) {
  traveler->year -= years;
  if (traveler->year < 1900) {
    traveler->year = 1900;
  }
}

void travel_forward_in_time(struct TimeTraveler *traveler, int years) {
  traveler->year += years;
  if (traveler->year > 2100) {
    traveler->year = 2100;
  }
}

int main() {
  struct TimeTraveler traveler = {
    .year = 2023,
    .month = 1,
    .day = 1,
    .hour = 0,
    .minute = 0,
    .second = 0
  };

  print_current_time(&traveler);

  travel_back_in_time(&traveler, 10);
  print_current_time(&traveler);

  travel_forward_in_time(&traveler, 5);
  print_current_time(&traveler);

  return 0;
}