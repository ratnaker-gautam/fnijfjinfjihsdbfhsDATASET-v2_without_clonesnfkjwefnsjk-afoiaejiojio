//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TIME_TRAVELS 10

struct TimeTravel {
  int year;
  char *location;
};

int main() {
  srand(time(NULL));

  // Initialize the time travel array.
  struct TimeTravel timeTravels[MAX_TIME_TRAVELS];
  for (int i = 0; i < MAX_TIME_TRAVELS; i++) {
    timeTravels[i].year = -1;
    timeTravels[i].location = NULL;
  }

  // Create a time travel simulator.
  int numTimeTravels = 0;
  while (numTimeTravels < MAX_TIME_TRAVELS) {
    // Get the year and location of the time travel.
    int year = rand() % 2023 + 1;
    char *location = NULL;
    switch (rand() % 4) {
      case 0:
        location = "London";
        break;
      case 1:
        location = "Paris";
        break;
      case 2:
        location = "New York";
        break;
      case 3:
        location = "Tokyo";
        break;
    }

    // Check if the time travel has already been recorded.
    int found = 0;
    for (int i = 0; i < numTimeTravels; i++) {
      if (timeTravels[i].year == year && strcmp(timeTravels[i].location, location) == 0) {
        found = 1;
        break;
      }
    }

    // If the time travel has not been recorded, add it to the array.
    if (!found) {
      timeTravels[numTimeTravels].year = year;
      timeTravels[numTimeTravels].location = location;
      numTimeTravels++;
    }
  }

  // Print the time travel array.
  printf("Time Travel Simulator\n");
  printf("---------------------\n");
  for (int i = 0; i < numTimeTravels; i++) {
    printf("%d: %s, %d\n", i + 1, timeTravels[i].location, timeTravels[i].year);
  }

  return 0;
}