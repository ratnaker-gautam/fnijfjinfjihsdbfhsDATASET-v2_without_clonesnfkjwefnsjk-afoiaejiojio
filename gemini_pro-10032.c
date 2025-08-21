//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: beginner-friendly
// TimeTravel.c: Explore time in your imagination

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Maximum number of time periods available for traversal
#define MAX_PERIODS 10

// Structure representing a single time period
typedef struct {
  int year;
  char* name;
} TimePeriod;

// Array of time periods available for traversal
TimePeriod periods[] = {
  {1900, "Victorian Era"},
  {1950, "Post-War America"},
  {1970, "Disco Era"},
  {1990, "Internet Era"},
  {2010, "Modern Era"},
  {2030, "Possible Future"},
  {2050, "Possible Future"},
  {2070, "Possible Future"},
  {2100, "Possible Future"},
  {2200, "Distant Future"}
};

// Function to generate a random time period
TimePeriod generate_random_period() {
  return periods[rand() % MAX_PERIODS];
}

// Function to simulate time travel
void time_travel(int year) {
  printf("You have arrived in the year %d.\n", year);

  // Randomly generate some events that might happen in this time period
  int num_events = rand() % 5;
  for (int i = 0; i < num_events; i++) {
    switch (rand() % 4) {
      case 0:
        printf("You meet a famous historical figure.\n");
        break;
      case 1:
        printf("You witness a major historical event.\n");
        break;
      case 2:
        printf("You experience a technological marvel of the time.\n");
        break;
      case 3:
        printf("You have a surreal and dreamlike encounter.\n");
        break;
    }
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  printf("Welcome to the Time Travel Simulator!\n");

  // Generate a random starting time period
  TimePeriod current = generate_random_period();
  printf("You are currently in the year %d, in the %s.\n", current.year, current.name);

  // Loop until the user decides to quit
  char input;
  do {
    // Display the menu of options
    printf("\nWhat would you like to do?\n");
    printf("1. Time travel to a specific year.\n");
    printf("2. Time travel to a random year.\n");
    printf("3. Quit.\n");

    // Get the user's input
    scanf(" %c", &input);

    // Handle the user's choice
    switch (input) {
      case '1':
        // Get the year the user wants to travel to
        int year;
        printf("Enter the year you want to travel to: ");
        scanf("%d", &year);

        // Time travel to the specified year
        time_travel(year);
        break;
      case '2':
        // Generate a random time period and time travel to it
        current = generate_random_period();
        time_travel(current.year);
        break;
      case '3':
        // Exit the program
        printf("Goodbye!\n");
        break;
      default:
        // Handle invalid input
        printf("Invalid input. Please choose a valid option.\n");
        break;
    }
  } while (input != '3');

  return 0;
}