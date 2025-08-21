//Gemma-7B DATASET v1.0 Category: Time Travel Simulator ; Style: automated
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

int main() {
  time_t t = time(NULL);
  srand(t);
  int year = 1900 + rand() % 111;
  int month = rand() % 12 + 1;
  int day = rand() % 30 + 1;
  int hour = rand() % 24;
  int minute = rand() % 60;

  printf("Time Travel Simulator\n");
  printf("Date: %d/%d/%d\n", day, month, year);
  printf("Time: %d:%d\n", hour, minute);

  switch (month) {
    case 1:
      printf("January\n");
      break;
    case 2:
      printf("February\n");
      break;
    case 3:
      printf("March\n");
      break;
    case 4:
      printf("April\n");
      break;
    case 5:
      printf("May\n");
      break;
    case 6:
      printf("June\n");
      break;
    case 7:
      printf("July\n");
      break;
    case 8:
      printf("August\n");
      break;
    case 9:
      printf("September\n");
      break;
    case 10:
      printf("October\n");
      break;
    case 11:
      printf("November\n");
      break;
    case 12:
      printf("December\n");
      break;
  }

  switch (hour) {
    case 0:
      printf("Midnight\n");
      break;
    case 6:
      printf("Early morning\n");
      break;
    case 12:
      printf("Noon\n");
      break;
    case 18:
      printf("Early evening\n");
      break;
    case 24:
      printf("Midnight\n");
      break;
  }

  return 0;
}