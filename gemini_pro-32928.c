//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CONVEYORS 5
#define NUM_CLAIM_AREAS 3

// Baggage types
typedef enum {
  REGULAR,
  OVERWEIGHT,
  FRAGILE
} baggage_type;

// Baggage structure
typedef struct {
  int id;
  baggage_type type;
  int weight;
} baggage;

// Conveyor structure
typedef struct {
  int id;
  int capacity;
  int speed;
  int num_bags;
  baggage *bags;
} conveyor;

// Claim area structure
typedef struct {
  int id;
  int capacity;
  int num_bags;
  baggage *bags;
} claim_area;

// Airport simulation
void airport_simulation() {
  // Create baggage
  baggage bags[NUM_BAGS];
  for (int i = 0; i < NUM_BAGS; i++) {
    bags[i].id = i;
    bags[i].type = rand() % 3;
    bags[i].weight = rand() % 100;
  }

  // Create conveyors
  conveyor conveyors[NUM_CONVEYORS];
  for (int i = 0; i < NUM_CONVEYORS; i++) {
    conveyors[i].id = i;
    conveyors[i].capacity = 100;
    conveyors[i].speed = rand() % 10;
    conveyors[i].num_bags = 0;
    conveyors[i].bags = malloc(sizeof(baggage) * conveyors[i].capacity);
  }

  // Create claim areas
  claim_area claim_areas[NUM_CLAIM_AREAS];
  for (int i = 0; i < NUM_CLAIM_AREAS; i++) {
    claim_areas[i].id = i;
    claim_areas[i].capacity = 100;
    claim_areas[i].num_bags = 0;
    claim_areas[i].bags = malloc(sizeof(baggage) * claim_areas[i].capacity);
  }

  // Simulate baggage handling
  for (int i = 0; i < NUM_BAGS; i++) {
    // Get a random conveyor
    int conveyor_id = rand() % NUM_CONVEYORS;
    conveyor *conveyor = &conveyors[conveyor_id];

    // Add the bag to the conveyor
    conveyor->bags[conveyor->num_bags] = bags[i];
    conveyor->num_bags++;

    // Simulate the conveyor moving
    sleep(conveyor->speed);

    // Get a random claim area
    int claim_area_id = rand() % NUM_CLAIM_AREAS;
    claim_area *claim_area = &claim_areas[claim_area_id];

    // Add the bag to the claim area
    claim_area->bags[claim_area->num_bags] = bags[i];
    claim_area->num_bags++;
  }

  // Print the results
  for (int i = 0; i < NUM_CLAIM_AREAS; i++) {
    printf("Claim area %d:\n", claim_areas[i].id);
    for (int j = 0; j < claim_areas[i].num_bags; j++) {
      printf("  Bag %d: type %d, weight %d\n", claim_areas[i].bags[j].id, claim_areas[i].bags[j].type,
             claim_areas[i].bags[j].weight);
    }
  }
}

int main() {
  // Initialize random seed
  srand(time(NULL));

  // Simulate the airport
  airport_simulation();

  return 0;
}