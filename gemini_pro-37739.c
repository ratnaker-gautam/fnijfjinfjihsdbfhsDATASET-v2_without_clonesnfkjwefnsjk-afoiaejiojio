//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of time travelers
#define MAX_TIME_TRAVELERS 10

// Define the maximum number of years that a time traveler can travel
#define MAX_YEARS 100

// Define the structure of a time traveler
typedef struct {
  int id;
  int year;
} TimeTraveler;

// Create an array of time travelers
TimeTraveler timeTravelers[MAX_TIME_TRAVELERS];

// Initialize the time travelers
void initializeTimeTravelers() {
  for (int i = 0; i < MAX_TIME_TRAVELERS; i++) {
    timeTravelers[i].id = i;
    timeTravelers[i].year = 2023;
  }
}

// Get a random year between the current year and the maximum year
int getRandomYear() {
  return rand() % (MAX_YEARS + 1) + 2023;
}

// Send a time traveler to a random year
void sendTimeTraveler(TimeTraveler *timeTraveler) {
  timeTraveler->year = getRandomYear();
  printf("Time traveler %d has been sent to the year %d.\n", timeTraveler->id, timeTraveler->year);
}

// Recall a time traveler to the present year
void recallTimeTraveler(TimeTraveler *timeTraveler) {
  timeTraveler->year = 2023;
  printf("Time traveler %d has been recalled to the present year.\n", timeTraveler->id);
}

// Simulate time travel
void simulateTimeTravel() {
  srand(time(NULL));
  initializeTimeTravelers();

  // Send some time travelers to random years
  for (int i = 0; i < MAX_TIME_TRAVELERS / 2; i++) {
    sendTimeTraveler(&timeTravelers[i]);
  }

  // Recall the time travelers
  for (int i = 0; i < MAX_TIME_TRAVELERS / 2; i++) {
    recallTimeTraveler(&timeTravelers[i]);
  }
}

// Print the status of the time travelers
void printTimeTravelers() {
  printf("\nCurrent status of the time travelers:\n");
  for (int i = 0; i < MAX_TIME_TRAVELERS; i++) {
    printf("Time traveler %d is in the year %d.\n", timeTravelers[i].id, timeTravelers[i].year);
  }
}

int main() {
  simulateTimeTravel();
  printTimeTravelers();

  return 0;
}