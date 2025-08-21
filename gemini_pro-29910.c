//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_TIME_TRAVELERS 100
#define MAX_TIME_PERIODS 1000

typedef struct {
  char name[50];
  int year_of_birth;
  int year_of_travel;
  int year_of_return;
} TimeTraveler;

typedef struct {
  int year;
  char description[100];
} TimePeriod;

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create an array of time travelers
  TimeTraveler time_travelers[MAX_TIME_TRAVELERS];

  // Create an array of time periods
  TimePeriod time_periods[MAX_TIME_PERIODS];

  // Generate random time travelers
  for (int i = 0; i < MAX_TIME_TRAVELERS; i++) {
    strcpy(time_travelers[i].name, "Time Traveler ");
    time_travelers[i].name[strlen(time_travelers[i].name)] = '0' + i;
    time_travelers[i].year_of_birth = rand() % 2000 + 1;
    time_travelers[i].year_of_travel = rand() % 2000 + 1;
    time_travelers[i].year_of_return = rand() % 2000 + 1;
  }

  // Generate random time periods
  for (int i = 0; i < MAX_TIME_PERIODS; i++) {
    time_periods[i].year = rand() % 2000 + 1;
    strcpy(time_periods[i].description, "Time Period ");
    time_periods[i].description[strlen(time_periods[i].description)] = '0' + i;
  }

  // Print the time travelers and time periods
  printf("Time Travelers:\n");
  for (int i = 0; i < MAX_TIME_TRAVELERS; i++) {
    printf("%s\n", time_travelers[i].name);
    printf("  Year of Birth: %d\n", time_travelers[i].year_of_birth);
    printf("  Year of Travel: %d\n", time_travelers[i].year_of_travel);
    printf("  Year of Return: %d\n", time_travelers[i].year_of_return);
    printf("\n");
  }

  printf("Time Periods:\n");
  for (int i = 0; i < MAX_TIME_PERIODS; i++) {
    printf("%s\n", time_periods[i].description);
    printf("  Year: %d\n", time_periods[i].year);
    printf("\n");
  }

  // Simulate time travel
  for (int i = 0; i < MAX_TIME_TRAVELERS; i++) {
    // Check if the time traveler has traveled
    if (time_travelers[i].year_of_travel > time_travelers[i].year_of_birth) {
      // Find the time period that the time traveler traveled to
      int time_period_index = -1;
      for (int j = 0; j < MAX_TIME_PERIODS; j++) {
        if (time_periods[j].year == time_travelers[i].year_of_travel) {
          time_period_index = j;
          break;
        }
      }

      // Print the time traveler's journey
      printf("%s traveled from %d to %d\n", time_travelers[i].name, time_travelers[i].year_of_birth, time_travelers[i].year_of_travel);
      printf("  Time Period: %s\n", time_periods[time_period_index].description);
      printf("  Description: %s\n", time_periods[time_period_index].description);
      printf("\n");
    }
  }

  return 0;
}