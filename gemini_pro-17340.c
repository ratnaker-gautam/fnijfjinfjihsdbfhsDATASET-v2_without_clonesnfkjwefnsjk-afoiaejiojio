//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10

typedef struct {
  int id;
  char *destination;
  int num_bags;
  int bags[MAX_BAGS];
} flight_t;

typedef struct {
  int id;
  char *status;
  int num_bags;
  int bags[MAX_BAGS];
} conveyor_t;

void print_flight(flight_t *flight) {
  printf("Flight %d to %s\n", flight->id, flight->destination);
  printf("Number of bags: %d\n", flight->num_bags);
  for (int i = 0; i < flight->num_bags; i++) {
    printf("Bag %d: %d\n", i + 1, flight->bags[i]);
  }
  printf("\n");
}

void print_conveyor(conveyor_t *conveyor) {
  printf("Conveyor %d\n", conveyor->id);
  printf("Status: %s\n", conveyor->status);
  printf("Number of bags: %d\n", conveyor->num_bags);
  for (int i = 0; i < conveyor->num_bags; i++) {
    printf("Bag %d: %d\n", i + 1, conveyor->bags[i]);
  }
  printf("\n");
}

int main() {
  srand(time(NULL));

  // Create 10 flights
  flight_t flights[MAX_FLIGHTS];
  for (int i = 0; i < MAX_FLIGHTS; i++) {
    flights[i].id = i + 1;
    flights[i].destination = "Unknown";
    flights[i].num_bags = 0;
  }

  // Create 5 conveyors
  conveyor_t conveyors[5];
  for (int i = 0; i < 5; i++) {
    conveyors[i].id = i + 1;
    conveyors[i].status = "Idle";
    conveyors[i].num_bags = 0;
  }

  // Simulate baggage handling
  while (1) {
    // Generate a new flight
    flight_t flight;
    flight.id = rand() % 100 + 1;
    flight.destination = "Unknown";
    flight.num_bags = rand() % 10 + 1;
    for (int i = 0; i < flight.num_bags; i++) {
      flight.bags[i] = rand() % 100 + 1;
    }

    // Find an available conveyor
    int conveyor_id = -1;
    for (int i = 0; i < 5; i++) {
      if (strcmp(conveyors[i].status, "Idle") == 0) {
        conveyor_id = i;
        break;
      }
    }

    // If no conveyor is available, wait
    if (conveyor_id == -1) {
      continue;
    }

    // Load the bags onto the conveyor
    conveyors[conveyor_id].status = "Loading";
    conveyors[conveyor_id].num_bags = flight.num_bags;
    for (int i = 0; i < flight.num_bags; i++) {
      conveyors[conveyor_id].bags[i] = flight.bags[i];
    }

    // Simulate the conveyor moving
    sleep(1);

    // Unload the bags from the conveyor
    conveyors[conveyor_id].status = "Unloading";
    for (int i = 0; i < conveyors[conveyor_id].num_bags; i++) {
      // Simulate a lost bag
      if (rand() % 100 < 10) {
        continue;
      }

      // Find the flight the bag belongs to
      int flight_id = -1;
      for (int j = 0; j < MAX_FLIGHTS; j++) {
        for (int k = 0; k < flights[j].num_bags; k++) {
          if (flights[j].bags[k] == conveyors[conveyor_id].bags[i]) {
            flight_id = j;
            break;
          }
        }
      }

      // If the flight is not found, ignore the bag
      if (flight_id == -1) {
        continue;
      }

      // Add the bag to the flight
      flights[flight_id].bags[flights[flight_id].num_bags] = conveyors[conveyor_id].bags[i];
      flights[flight_id].num_bags++;
    }

    // Reset the conveyor
    conveyors[conveyor_id].status = "Idle";
    conveyors[conveyor_id].num_bags = 0;
  }

  return 0;
}