//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of cars in the simulation
#define MAX_CARS 100

// Define the maximum speed of a car
#define MAX_SPEED 100

// Define the probability of a car changing lanes
#define LANE_CHANGE_PROBABILITY 0.1

// Define the probability of a car braking
#define BRAKING_PROBABILITY 0.05

// Define the deceleration rate of a car
#define DECELERATION_RATE 10

// Define the acceleration rate of a car
#define ACCELERATION_RATE 5

// Define the time step for the simulation
#define TIME_STEP 1

// Define the length of the road
#define ROAD_LENGTH 1000

// Define the number of lanes
#define NUM_LANES 3

// Define the structure of a car
typedef struct {
  int id;        // The ID of the car
  int lane;      // The lane the car is in
  int position;  // The position of the car on the road
  int speed;     // The speed of the car
} Car;

// Create an array of cars
Car cars[MAX_CARS];

// Initialize the simulation
void init_simulation() {
  // Set the number of cars to 0
  int num_cars = 0;

  // Create cars and randomly assign them to lanes and positions
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].id = i;
    cars[i].lane = rand() % NUM_LANES;
    cars[i].position = rand() % ROAD_LENGTH;
    cars[i].speed = rand() % MAX_SPEED;
    num_cars++;
  }
}

// Update the position of a car
void update_car_position(Car *car) {
  // Update the car's position based on its speed and the time step
  car->position += car->speed * TIME_STEP;

  // If the car has reached the end of the road, wrap it around to the beginning
  if (car->position > ROAD_LENGTH) {
    car->position -= ROAD_LENGTH;
  }
}

// Update the speed of a car
void update_car_speed(Car *car) {
  // Decelerate the car if it is too close to the car in front of it
  if (car->position < cars[car->id - 1].position && car->speed > cars[car->id - 1].speed) {
    car->speed -= DECELERATION_RATE * TIME_STEP;
  }

  // Accelerate the car if it is too far behind the car in front of it
  if (car->position > cars[car->id + 1].position && car->speed < cars[car->id + 1].speed) {
    car->speed += ACCELERATION_RATE * TIME_STEP;
  }

  // Limit the car's speed to the maximum speed
  if (car->speed > MAX_SPEED) {
    car->speed = MAX_SPEED;
  }

  // If the car is braking, reduce its speed
  if (rand() < BRAKING_PROBABILITY) {
    car->speed -= DECELERATION_RATE * TIME_STEP;
  }
}

// Update the lane of a car
void update_car_lane(Car *car) {
  // If the car is in the leftmost lane and is trying to change lanes, move it to the right lane
  if (car->lane == 0 && rand() < LANE_CHANGE_PROBABILITY) {
    car->lane++;
  }

  // If the car is in the rightmost lane and is trying to change lanes, move it to the left lane
  if (car->lane == NUM_LANES - 1 && rand() < LANE_CHANGE_PROBABILITY) {
    car->lane--;
  }
}

// Update the simulation
void update_simulation() {
  // Update the position of each car
  for (int i = 0; i < MAX_CARS; i++) {
    update_car_position(&cars[i]);
  }

  // Update the speed of each car
  for (int i = 0; i < MAX_CARS; i++) {
    update_car_speed(&cars[i]);
  }

  // Update the lane of each car
  for (int i = 0; i < MAX_CARS; i++) {
    update_car_lane(&cars[i]);
  }
}

// Print the results of the simulation
void print_results() {
  // Print the ID, lane, position, and speed of each car
  for (int i = 0; i < MAX_CARS; i++) {
    printf("Car %d: lane %d, position %d, speed %d\n", cars[i].id, cars[i].lane, cars[i].position, cars[i].speed);
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the simulation
  init_simulation();

  // Update the simulation for a given number of time steps
  for (int i = 0; i < 1000; i++) {
    update_simulation();
  }

  // Print the results of the simulation
  print_results();

  return 0;
}