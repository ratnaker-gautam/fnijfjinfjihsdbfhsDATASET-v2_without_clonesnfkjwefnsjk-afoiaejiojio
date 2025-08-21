//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CHECKINS 5
#define NUM_CONVEYORS 3

typedef struct {
  int id;
  int weight;
  int destination;
} Bag;

typedef struct {
  int id;
  int current_bag;
  int destination;
} Conveyor;

void print_bags(Bag *bags, int num_bags) {
  for (int i = 0; i < num_bags; i++) {
    printf("Bag %d: weight %d, destination %d\n", bags[i].id, bags[i].weight, bags[i].destination);
  }
}

void print_conveyors(Conveyor *conveyors, int num_conveyors) {
  for (int i = 0; i < num_conveyors; i++) {
    printf("Conveyor %d: current bag %d, destination %d\n", conveyors[i].id, conveyors[i].current_bag, conveyors[i].destination);
  }
}

int main() {
  srand(time(NULL));

  // Create bags
  Bag bags[NUM_BAGS];
  for (int i = 0; i < NUM_BAGS; i++) {
    bags[i].id = i;
    bags[i].weight = rand() % 50 + 1;
    bags[i].destination = rand() % NUM_CONVEYORS;
  }

  // Create check-in desks
  int checkins[NUM_CHECKINS];
  for (int i = 0; i < NUM_CHECKINS; i++) {
    checkins[i] = 0;
  }

  // Create conveyors
  Conveyor conveyors[NUM_CONVEYORS];
  for (int i = 0; i < NUM_CONVEYORS; i++) {
    conveyors[i].id = i;
    conveyors[i].current_bag = -1;
    conveyors[i].destination = -1;
  }

  // Simulation loop
  int num_bags_remaining = NUM_BAGS;
  while (num_bags_remaining > 0) {
    // Check in bags
    for (int i = 0; i < NUM_CHECKINS; i++) {
      if (checkins[i] == 0) {
        int bag_index = rand() % NUM_BAGS;
        if (bags[bag_index].weight <= 50) {
          checkins[i] = 1;
          bags[bag_index].destination = rand() % NUM_CONVEYORS;
          num_bags_remaining--;
        }
      }
    }

    // Move bags on conveyors
    for (int i = 0; i < NUM_CONVEYORS; i++) {
      if (conveyors[i].current_bag != -1) {
        if (conveyors[i].current_bag == conveyors[i].destination) {
          conveyors[i].current_bag = -1;
        } else {
          conveyors[i].current_bag++;
        }
      } else {
        for (int j = 0; j < NUM_BAGS; j++) {
          if (bags[j].destination == i) {
            conveyors[i].current_bag = j;
            break;
          }
        }
      }
    }
  }

  // Print results
  printf("Bags:\n");
  print_bags(bags, NUM_BAGS);
  printf("Conveyors:\n");
  print_conveyors(conveyors, NUM_CONVEYORS);

  return 0;
}