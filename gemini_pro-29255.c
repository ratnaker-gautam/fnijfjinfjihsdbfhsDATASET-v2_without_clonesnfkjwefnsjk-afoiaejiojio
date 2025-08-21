//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_TIME_TRAVELERS 10
#define MAX_TIME_PERIODS 10

// Time traveler data structures
typedef struct {
  char name[20];
  int age;
  char destination_period[20];
  char return_period[20];
} time_traveler;

// Time period data structures
typedef struct {
  char name[20];
  int year;
  char description[100];
} time_period;

// Global variables
time_traveler time_travelers[MAX_TIME_TRAVELERS];
time_period time_periods[MAX_TIME_PERIODS];
int num_time_travelers = 0;
int num_time_periods = 0;

// Function prototypes
void add_time_traveler(char *name, int age, char *destination_period, char *return_period);
void add_time_period(char *name, int year, char *description);
void print_time_travelers();
void print_time_periods();
void time_travel(time_traveler *traveler);

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Add some time travelers
  add_time_traveler("Alice", 25, "1950", "2020");
  add_time_traveler("Bob", 30, "1980", "2020");
  add_time_traveler("Charlie", 35, "2000", "2020");

  // Add some time periods
  add_time_period("1950s", 1950, "The era of rock and roll and poodle skirts");
  add_time_period("1960s", 1960, "The era of the space race and the civil rights movement");
  add_time_period("1970s", 1970, "The era of disco and Watergate");
  add_time_period("1980s", 1980, "The era of MTV and the Rubik's Cube");
  add_time_period("1990s", 1990, "The era of grunge and the internet");
  add_time_period("2000s", 2000, "The era of smartphones and social media");
  add_time_period("2010s", 2010, "The era of the selfie and the meme");
  add_time_period("2020s", 2020, "The era of the coronavirus pandemic");

  // Print the time travelers
  print_time_travelers();

  // Print the time periods
  print_time_periods();

  // Time travel!
  for (int i = 0; i < num_time_travelers; i++) {
    time_travel(&time_travelers[i]);
  }

  return 0;
}

void add_time_traveler(char *name, int age, char *destination_period, char *return_period) {
  strcpy(time_travelers[num_time_travelers].name, name);
  time_travelers[num_time_travelers].age = age;
  strcpy(time_travelers[num_time_travelers].destination_period, destination_period);
  strcpy(time_travelers[num_time_travelers].return_period, return_period);
  num_time_travelers++;
}

void add_time_period(char *name, int year, char *description) {
  strcpy(time_periods[num_time_periods].name, name);
  time_periods[num_time_periods].year = year;
  strcpy(time_periods[num_time_periods].description, description);
  num_time_periods++;
}

void print_time_travelers() {
  printf("Time travelers:\n");
  for (int i = 0; i < num_time_travelers; i++) {
    printf("  %s (%d): %s to %s\n", time_travelers[i].name, time_travelers[i].age, time_travelers[i].destination_period, time_travelers[i].return_period);
  }
}

void print_time_periods() {
  printf("Time periods:\n");
  for (int i = 0; i < num_time_periods; i++) {
    printf("  %s (%d): %s\n", time_periods[i].name, time_periods[i].year, time_periods[i].description);
  }
}

void time_travel(time_traveler *traveler) {
  // Find the traveler's destination time period
  time_period *destination_period = NULL;
  for (int i = 0; i < num_time_periods; i++) {
    if (strcmp(time_periods[i].name, traveler->destination_period) == 0) {
      destination_period = &time_periods[i];
      break;
    }
  }

  // Find the traveler's return time period
  time_period *return_period = NULL;
  for (int i = 0; i < num_time_periods; i++) {
    if (strcmp(time_periods[i].name, traveler->return_period) == 0) {
      return_period = &time_periods[i];
      break;
    }
  }

  // Check that the time traveler's destination and return time periods are valid
  if (destination_period == NULL || return_period == NULL) {
    printf("Invalid time period for time traveler %s\n", traveler->name);
    return;
  }

  // Time travel!
  printf("%s travels from %d to %d:\n", traveler->name, destination_period->year, return_period->year);
  printf("  %s\n", destination_period->description);
  printf("  %s\n", return_period->description);
}