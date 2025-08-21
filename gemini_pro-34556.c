//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of time travelers
#define MAX_TRAVELERS 10

// Define the structure of a time traveler
typedef struct {
  int id;
  int year_of_birth;
  int year_of_travel;
  int destination_year;
} time_traveler;

// Create an array of time travelers
time_traveler travelers[MAX_TRAVELERS];

// Initialize the array of time travelers
void init_travelers() {
  for (int i = 0; i < MAX_TRAVELERS; i++) {
    travelers[i].id = i;
    travelers[i].year_of_birth = 1900 + rand() % 100;
    travelers[i].year_of_travel = 2000 + rand() % 100;
    travelers[i].destination_year = 1900 + rand() % 100;
  }
}

// Print the array of time travelers
void print_travelers() {
  printf("Time Travelers:\n");
  for (int i = 0; i < MAX_TRAVELERS; i++) {
    printf("  ID: %d, Year of Birth: %d, Year of Travel: %d, Destination Year: %d\n",
      travelers[i].id, travelers[i].year_of_birth, travelers[i].year_of_travel, travelers[i].destination_year);
  }
}

// Simulate time travel
void simulate_time_travel() {
  // Loop through the array of time travelers
  for (int i = 0; i < MAX_TRAVELERS; i++) {
    // Check if the time traveler is traveling to the past
    if (travelers[i].destination_year < travelers[i].year_of_birth) {
      // Print a message indicating that the time traveler is traveling to the past
      printf("Time Traveler %d is traveling to the past!\n", travelers[i].id);

      // Calculate the time difference between the year of travel and the destination year
      int time_difference = travelers[i].year_of_travel - travelers[i].destination_year;

      // Subtract the time difference from the time traveler's year of birth
      travelers[i].year_of_birth -= time_difference;
    }
    // Otherwise, the time traveler is traveling to the future
    else {
      // Print a message indicating that the time traveler is traveling to the future
      printf("Time Traveler %d is traveling to the future!\n", travelers[i].id);

      // Calculate the time difference between the year of travel and the destination year
      int time_difference = travelers[i].destination_year - travelers[i].year_of_travel;

      // Add the time difference to the time traveler's year of birth
      travelers[i].year_of_birth += time_difference;
    }
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the array of time travelers
  init_travelers();

  // Print the array of time travelers
  print_travelers();

  // Simulate time travel
  simulate_time_travel();

  // Print the array of time travelers
  print_travelers();

  return 0;
}