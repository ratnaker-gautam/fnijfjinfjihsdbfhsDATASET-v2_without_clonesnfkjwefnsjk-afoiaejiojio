//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX 100

// Car structure
typedef struct car {
  int id; // Car ID
  int speed;  // Car speed
  int distance; // Car distance from the start
} car;

// Function to generate a random car
car generate_car(int id) {
  car c;
  c.id = id;
  c.speed = rand() % 10 + 1; // Speed between 1 and 10
  c.distance = 0;
  return c;
}

// Function to move a car
void move_car(car *c) { c->distance += c->speed; }

// Function to print the traffic flow
void print_traffic_flow(car *cars, int num_cars) {
  for (int i = 0; i < num_cars; i++) {
    for (int j = 0; j < cars[i].distance; j++) { printf("="); }
    printf("C%d ", cars[i].id);
  }
  printf("\n");
}

// Function to run the simulation
void run_simulation(int num_cars, int num_steps) {
  // Initialize the cars
  car cars[MAX];
  for (int i = 0; i < num_cars; i++) { cars[i] = generate_car(i); }

  // Run the simulation
  for (int i = 0; i < num_steps; i++) {
    // Move the cars
    for (int j = 0; j < num_cars; j++) { move_car(&cars[j]); }

    // Print the traffic flow
    print_traffic_flow(cars, num_cars);
  }
}

int main() {
  // Set the random seed
  srand(time(NULL));

  // Run the simulation
  run_simulation(10, 100);

  return 0;
}