//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables
int year = 1900;
int month = 1;
int day = 1;
int hour = 0;
int minute = 0;
int second = 0;

// Function to print the current time
void print_time() {
  printf("%04d-%02d-%02d %02d:%02d:%02d\n", year, month, day, hour, minute, second);
}

// Function to travel forward in time
void time_travel_forward(int years, int months, int days, int hours, int minutes, int seconds) {
  year += years;
  month += months;
  day += days;
  hour += hours;
  minute += minutes;
  second += seconds;

  // Handle overflow
  if (month > 12) {
    year++;
    month -= 12;
  }
  if (day > 31) {
    month++;
    day -= 31;
  }
  if (hour > 23) {
    day++;
    hour -= 24;
  }
  if (minute > 59) {
    hour++;
    minute -= 60;
  }
  if (second > 59) {
    minute++;
    second -= 60;
  }
}

// Function to travel backward in time
void time_travel_backward(int years, int months, int days, int hours, int minutes, int seconds) {
  year -= years;
  month -= months;
  day -= days;
  hour -= hours;
  minute -= minutes;
  second -= seconds;

  // Handle underflow
  if (month < 1) {
    year--;
    month += 12;
  }
  if (day < 1) {
    month--;
    day += 31;
  }
  if (hour < 0) {
    day--;
    hour += 24;
  }
  if (minute < 0) {
    hour--;
    minute += 60;
  }
  if (second < 0) {
    minute--;
    second += 60;
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Print the initial time
  print_time();

  // Time travel forward
  time_travel_forward(rand() % 100, rand() % 12, rand() % 31, rand() % 24, rand() % 60, rand() % 60);

  // Print the new time
  print_time();

  // Time travel backward
  time_travel_backward(rand() % 100, rand() % 12, rand() % 31, rand() % 24, rand() % 60, rand() % 60);

  // Print the final time
  print_time();

  return 0;
}