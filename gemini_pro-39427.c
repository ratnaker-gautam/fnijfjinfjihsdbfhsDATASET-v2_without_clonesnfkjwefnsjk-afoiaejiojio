//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of years we can travel
#define MAX_YEARS 100

// Define the minimum number of years we can travel
#define MIN_YEARS -100

// Get a random number between two values
int get_random_number(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Get a random year between two years
int get_random_year(int min_year, int max_year) {
  return get_random_number(min_year, max_year);
}

// Get a random event
char* get_random_event() {
  // Define an array of possible events
  char* events[] = {
    "You met a friendly dinosaur",
    "You won the lottery",
    "You became a famous scientist",
    "You discovered a new planet",
    "You time traveled again"
  };

  // Get a random index
  int index = get_random_number(0, 4);

  // Return the event at the random index
  return events[index];
}

// Get a random year and event
void get_random_time_travel_experience(int* year, char** event) {
  // Get a random year
  *year = get_random_year(MIN_YEARS, MAX_YEARS);

  // Get a random event
  *event = get_random_event();
}

// Print a time travel experience
void print_time_travel_experience(int year, char* event) {
  printf("You traveled to the year %d and %s!\n", year, event);
}

// Main function
int main() {
  // Set the random seed
  srand(time(NULL));

  // Get a random time travel experience
  int year;
  char* event;
  get_random_time_travel_experience(&year, &event);

  // Print the time travel experience
  print_time_travel_experience(year, event);

  return 0;
}