//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: visionary
// Behold, the visionary C Traffic Light Controller!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Enumerations of the traffic light states and car directions
typedef enum { RED, GREEN, YELLOW } TrafficLightState;
typedef enum { NORTH, SOUTH, EAST, WEST } CarDirection;

// Constants for determining car arrival frequency and duration
#define MAX_CARS 100
#define MAX_ARRIVAL_TIME 10
#define MAX_DURATION_TIME 5

// Global variables to track the traffic light state and car arrivals
TrafficLightState trafficLightState = RED;
int carArrivals[4] = {0, 0, 0, 0};

// Function to simulate car arrivals at random intervals
void generateCarArrivals() {
  for (int i = 0; i < MAX_CARS; i++) {
    // Generate a random arrival time and duration for each car
    int arrivalTime = rand() % (MAX_ARRIVAL_TIME + 1);
    int durationTime = rand() % (MAX_DURATION_TIME + 1);
    carArrivals[rand() % 4] |= 1 << arrivalTime;
    carArrivals[rand() % 4] |= 1 << (arrivalTime + durationTime);
  }
}

// Function to update the traffic light state based on car arrivals
void updateTrafficLight() {
  int activeDirections = 0;
  for (int i = 0; i < 4; i++) {
    if (carArrivals[i] & (1 << 0)) {
      activeDirections |= 1 << i;
    }
  }
  switch (trafficLightState) {
    case RED:
      if (activeDirections) {
        trafficLightState = GREEN;
      }
      break;
    case GREEN:
      if (!activeDirections) {
        trafficLightState = YELLOW;
      }
      break;
    case YELLOW:
      trafficLightState = RED;
      break;
  }
}

// Function to print the traffic light state and car arrivals
void displayStatus() {
  printf("Traffic Light: %s\n", trafficLightState == RED ? "RED" : trafficLightState == GREEN ? "GREEN" : "YELLOW");
  printf("Car Arrivals:\n");
  for (int i = 0; i < 4; i++) {
    printf("%s:\t", i == NORTH ? "NORTH" : i == SOUTH ? "SOUTH" : i == EAST ? "EAST" : "WEST");
    for (int j = 0; j < MAX_ARRIVAL_TIME + MAX_DURATION_TIME; j++) {
      printf("%d", (carArrivals[i] >> j) & 1);
    }
    printf("\n");
  }
}

int main() {
  // Seed the random number generator with the current time
  srand(time(NULL));

  // Generate car arrivals
  generateCarArrivals();

  // Run the traffic light simulation for 100 time steps
  int timeStep = 0;
  while (timeStep++ < 100) {
    // Update the traffic light state
    updateTrafficLight();

    // Print the traffic light state and car arrivals
    displayStatus();

    // Shift the car arrival mask to simulate car departures
    for (int i = 0; i < 4; i++) {
      carArrivals[i] >>= 1;
    }
  }

  return 0;
}