//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_FLIGHTS 10
#define MAX_DELAY 60

typedef struct {
  int id;
  int flight_id;
  int delay;
} bag_t;

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create the bags
  bag_t bags[NUM_BAGS];
  for (int i = 0; i < NUM_BAGS; i++) {
    bags[i].id = i;
    bags[i].flight_id = rand() % NUM_FLIGHTS;
    bags[i].delay = rand() % MAX_DELAY;
  }

  // Create the flights
  int flights[NUM_FLIGHTS];
  for (int i = 0; i < NUM_FLIGHTS; i++) {
    flights[i] = 0;
  }

  // Simulate the baggage handling process
  int time = 0;
  while (time < 600) {
    // Update the flights
    for (int i = 0; i < NUM_FLIGHTS; i++) {
      if (flights[i] > 0) {
        flights[i]--;
      }
    }

    // Move the bags
    for (int i = 0; i < NUM_BAGS; i++) {
      if (bags[i].delay > 0) {
        bags[i].delay--;
      } else if (flights[bags[i].flight_id] == 0) {
        flights[bags[i].flight_id] = MAX_DELAY;
        printf("Bag %d is loaded onto flight %d\n", bags[i].id, bags[i].flight_id);
      }
    }

    // Increment the time
    time++;
  }

  // Print the final status of the bags
  for (int i = 0; i < NUM_BAGS; i++) {
    if (flights[bags[i].flight_id] == 0) {
      printf("Bag %d missed its flight\n", bags[i].id);
    }
  }

  return 0;
}