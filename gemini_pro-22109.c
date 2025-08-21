//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of time travelers
#define MAX_TRAVELERS 10

// Define the maximum number of time periods
#define MAX_PERIODS 10

// Define the maximum number of time jumps
#define MAX_JUMPS 10

// Define the time unit
#define TIME_UNIT 1000

// Define the time period
struct TimePeriod {
  int start;
  int end;
};

// Define the time traveler
struct TimeTraveler {
  int id;
  int currentPeriod;
  int jumps;
};

// Create the time periods
struct TimePeriod periods[MAX_PERIODS];

// Create the time travelers
struct TimeTraveler travelers[MAX_TRAVELERS];

// Initialize the time periods
void initPeriods() {
  for (int i = 0; i < MAX_PERIODS; i++) {
    periods[i].start = i * TIME_UNIT;
    periods[i].end = (i + 1) * TIME_UNIT;
  }
}

// Initialize the time travelers
void initTravelers() {
  for (int i = 0; i < MAX_TRAVELERS; i++) {
    travelers[i].id = i;
    travelers[i].currentPeriod = 0;
    travelers[i].jumps = 0;
  }
}

// Print the time periods
void printPeriods() {
  for (int i = 0; i < MAX_PERIODS; i++) {
    printf("Period %d: %d-%d\n", i, periods[i].start, periods[i].end);
  }
}

// Print the time travelers
void printTravelers() {
  for (int i = 0; i < MAX_TRAVELERS; i++) {
    printf("Traveler %d: %d-%d-%d\n", i, travelers[i].id, travelers[i].currentPeriod, travelers[i].jumps);
  }
}

// Generate a random time jump
int generateTimeJump() {
  return rand() % MAX_JUMPS;
}

// Perform a time jump
void performTimeJump(struct TimeTraveler *traveler) {
  // Generate a random time jump
  int jump = generateTimeJump();

  // Update the traveler's current period
  traveler->currentPeriod += jump;

  // Increment the traveler's jumps
  traveler->jumps++;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the time periods
  initPeriods();

  // Initialize the time travelers
  initTravelers();

  // Print the time periods
  printPeriods();

  // Print the time travelers
  printTravelers();

  // Perform time jumps
  for (int i = 0; i < MAX_JUMPS; i++) {
    // Get a random time traveler
    int travelerIndex = rand() % MAX_TRAVELERS;

    // Perform a time jump
    performTimeJump(&travelers[travelerIndex]);

    // Print the time travelers
    printTravelers();
  }

  return 0;
}