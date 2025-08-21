//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of bags and the maximum capacity of the conveyor belt
#define MAX_BAGS 100
#define MAX_CAPACITY 50

// Define the structure of a bag
typedef struct bag {
  int id;
  int weight;
  int destination;
} bag;

// Define the structure of the conveyor belt
typedef struct conveyor_belt {
  bag *bags[MAX_CAPACITY];
  int num_bags;
} conveyor_belt;

// Initialize the random number generator
void init_random() {
  srand(time(NULL));
}

// Generate a random bag
bag generate_bag() {
  bag b;
  b.id = rand() % 1000;
  b.weight = rand() % 100;
  b.destination = rand() % 10;
  return b;
}

// Initialize the conveyor belt
void init_conveyor_belt(conveyor_belt *c) {
  c->num_bags = 0;
  for (int i = 0; i < MAX_CAPACITY; i++) {
    c->bags[i] = NULL;
  }
}

// Add a bag to the conveyor belt
int add_bag_to_conveyor_belt(conveyor_belt *c, bag *b) {
  if (c->num_bags >= MAX_CAPACITY) {
    return -1;  // Error: conveyor belt is full
  }

  c->bags[c->num_bags] = b;
  c->num_bags++;
  return 0;  // Success
}

// Remove a bag from the conveyor belt
int remove_bag_from_conveyor_belt(conveyor_belt *c, int index) {
  if (index < 0 || index >= c->num_bags) {
    return -1;  // Error: invalid index
  }

  for (int i = index; i < c->num_bags - 1; i++) {
    c->bags[i] = c->bags[i + 1];
  }

  c->num_bags--;
  return 0;  // Success
}

// Simulate the movement of bags on the conveyor belt
void simulate_conveyor_belt(conveyor_belt *c) {
  while (c->num_bags > 0) {
    // Get the first bag on the conveyor belt
    bag *b = c->bags[0];

    // Move the bag to its destination
    printf("Bag %d (weight: %d) is moving to destination %d.\n", b->id, b->weight, b->destination);

    // Remove the bag from the conveyor belt
    remove_bag_from_conveyor_belt(c, 0);
  }
}

// Print the status of the conveyor belt
void print_conveyor_belt_status(conveyor_belt *c) {
  printf("Conveyor belt status:\n");
  for (int i = 0; i < c->num_bags; i++) {
    bag *b = c->bags[i];
    printf("Bag %d (weight: %d) is on the conveyor belt.\n", b->id, b->weight);
  }
}

int main() {
  // Initialize the random number generator
  init_random();

  // Initialize the conveyor belt
  conveyor_belt c;
  init_conveyor_belt(&c);

  // Generate bags and add them to the conveyor belt
  for (int i = 0; i < MAX_BAGS; i++) {
    bag b = generate_bag();
    add_bag_to_conveyor_belt(&c, &b);
  }

  // Print the initial status of the conveyor belt
  printf("Initial conveyor belt status:\n");
  print_conveyor_belt_status(&c);

  // Simulate the movement of bags on the conveyor belt
  simulate_conveyor_belt(&c);

  // Print the final status of the conveyor belt
  printf("Final conveyor belt status:\n");
  print_conveyor_belt_status(&c);

  return 0;
}