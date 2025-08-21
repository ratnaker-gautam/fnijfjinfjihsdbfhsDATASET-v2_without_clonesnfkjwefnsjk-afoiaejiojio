//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Define the types of baggage
#define NORMAL 0
#define FRAGILE 1
#define HEAVY 2

// Define the simulation parameters
#define MAX_BAGS 100
#define MAX_TIME 1000

// Define the baggage handling system
typedef struct Baggage {
  int type;
  int arrival_time;
  int handling_time;
  int departure_time;
} Baggage;

typedef struct HandlingSystem {
  Baggage bags[MAX_BAGS];
  int num_bags;
  int current_time;
} HandlingSystem;

// Generate a random baggage
Baggage generate_baggage() {
  Baggage baggage;
  baggage.type = rand() % 3;
  baggage.arrival_time = rand() % MAX_TIME;
  baggage.handling_time = rand() % 100;
  baggage.departure_time = -1;
  return baggage;
}

// Initialize the baggage handling system
void initialize_system(HandlingSystem *system) {
  system->num_bags = 0;
  system->current_time = 0;
}

// Add a baggage to the system
void add_baggage(HandlingSystem *system, Baggage baggage) {
  system->bags[system->num_bags] = baggage;
  system->num_bags++;
}

// Handle a baggage
void handle_baggage(HandlingSystem *system) {
  int i;
  for (i = 0; i < system->num_bags; i++) {
    if (system->bags[i].departure_time == -1 && system->current_time >= system->bags[i].arrival_time) {
      system->bags[i].departure_time = system->current_time + system->bags[i].handling_time;
    }
  }
}

// Update the system
void update_system(HandlingSystem *system) {
  system->current_time++;
}

// Print the system status
void print_system(HandlingSystem *system) {
  int i;
  printf("Current time: %d\n", system->current_time);
  printf("Number of bags: %d\n", system->num_bags);
  printf("Bags:\n");
  for (i = 0; i < system->num_bags; i++) {
    printf("  Type: %d, Arrival time: %d, Handling time: %d, Departure time: %d\n",
           system->bags[i].type, system->bags[i].arrival_time, system->bags[i].handling_time, system->bags[i].departure_time);
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the baggage handling system
  HandlingSystem system;
  initialize_system(&system);

  // Add 100 random baggages to the system
  int i;
  for (i = 0; i < MAX_BAGS; i++) {
    add_baggage(&system, generate_baggage());
  }

  // Run the simulation for 1000 time units
  for (i = 0; i < MAX_TIME; i++) {
    handle_baggage(&system);
    update_system(&system);
  }

  // Print the system status
  print_system(&system);

  return 0;
}