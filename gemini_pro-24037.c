//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TIME_TRAVELERS 10
#define MAX_DESTINATIONS 10

// Define the time traveler struct
typedef struct {
  int id;
  char name[50];
  int destination;
  int departure_time;
  int arrival_time;
} TimeTraveler;

// Define the destination struct
typedef struct {
  int id;
  char name[50];
  int era;
} Destination;

// Create an array of time travelers
TimeTraveler time_travelers[MAX_TIME_TRAVELERS];

// Create an array of destinations
Destination destinations[MAX_DESTINATIONS];

// Initialize the time travel simulator
void init_simulator() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create the time travelers
  for (int i = 0; i < MAX_TIME_TRAVELERS; i++) {
    time_travelers[i].id = i;
    sprintf(time_travelers[i].name, "Time Traveler %d", i);
    time_travelers[i].destination = rand() % MAX_DESTINATIONS;
    time_travelers[i].departure_time = 2022;
    time_travelers[i].arrival_time = time_travelers[i].departure_time + rand() % 100;
  }

  // Create the destinations
  for (int i = 0; i < MAX_DESTINATIONS; i++) {
    destinations[i].id = i;
    sprintf(destinations[i].name, "Destination %d", i);
    destinations[i].era = rand() % 10000;
  }
}

// Run the time travel simulator
void run_simulator() {
  // Loop through the time travelers
  for (int i = 0; i < MAX_TIME_TRAVELERS; i++) {
    // Get the time traveler's destination
    Destination destination = destinations[time_travelers[i].destination];

    // Print the time traveler's information
    printf("Time Traveler %d (%s):\n", time_travelers[i].id, time_travelers[i].name);
    printf("  Destination: %s (%d)\n", destination.name, destination.era);
    printf("  Departure Time: %d\n", time_travelers[i].departure_time);
    printf("  Arrival Time: %d\n", time_travelers[i].arrival_time);
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the time travel simulator
  init_simulator();

  // Run the time travel simulator
  run_simulator();

  return 0;
}