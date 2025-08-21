//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <assert.h>
#include <string.h>

#define MAX_CARS 1000
#define MAX_LANES 4
#define MAX_SPEED 10
#define ROAD_LENGTH 1000

// Define the possible states of a car
typedef enum {ENTERING, DRIVING, EXITING} car_state;

// Define the data structure for a car
typedef struct {
  int id;
  int lane;
  int speed;
  car_state state;
  int enter_time;
  int exit_time;
} car;

// Define the data structure for the road
typedef struct {
  int num_cars;
  car cars[MAX_CARS];
  int num_lanes;
  int speed_limit;
  int length;
} road;

// Initialize the road
void init_road(road *r) {
  r->num_cars = 0;
  r->num_lanes = MAX_LANES;
  r->speed_limit = MAX_SPEED;
  r->length = ROAD_LENGTH;
}

// Create a new car
car *create_car(road *r) {
  car *c = malloc(sizeof(car));
  c->id = r->num_cars++;
  c->lane = rand() % r->num_lanes;
  c->speed = rand() % r->speed_limit;
  c->state = ENTERING;
  c->enter_time = time(NULL);
  c->exit_time = -1;
  return c;
}

// Destroy a car
void destroy_car(car *c) {
  free(c);
}

// Add a car to the road
void add_car(road *r, car *c) {
  assert(r->num_cars < MAX_CARS);
  r->cars[r->num_cars++] = *c;
}

// Remove a car from the road
void remove_car(road *r, car *c) {
  int i;
  for (i = 0; i < r->num_cars; i++) {
    if (&r->cars[i] == c) {
      r->cars[i] = r->cars[--(r->num_cars)];
      break;
    }
  }
}

// Update the state of a car
void update_car(road *r, car *c) {
  switch (c->state) {
    case ENTERING:
      if (c->speed == 0) {
        c->state = DRIVING;
      } else {
        c->speed--;
      }
      break;
    case DRIVING:
      if (c->speed == 0) {
        c->state = EXITING;
      } else {
        c->speed--;
      }
      break;
    case EXITING:
      if (c->speed == 0) {
        c->state = ENTERING;
      } else {
        c->speed--;
      }
      break;
  }
}

// Simulate the traffic flow on the road
void simulate_traffic(road *r) {
  int i;
  while (1) {
    // Create new cars
    for (i = 0; i < rand() % 10; i++) {
      car *c = create_car(r);
      add_car(r, c);
    }

    // Update the state of each car
    for (i = 0; i < r->num_cars; i++) {
      update_car(r, &r->cars[i]);
    }

    // Remove cars that have exited the road
    for (i = 0; i < r->num_cars; i++) {
      if (r->cars[i].state == EXITING && r->cars[i].speed == 0) {
        remove_car(r, &r->cars[i]);
      }
    }

    // Print the state of the road
    print_road(r);

    // Sleep for 1 second
    sleep(1);
  }
}

// Print the state of the road
void print_road(road *r) {
  int i, j;
  for (i = 0; i < r->length; i++) {
    for (j = 0; j < r->num_lanes; j++) {
      printf("%c", r->cars[i].state == DRIVING ? '#' : '.');
    }
    printf("\n");
  }
}

// Main function
int main() {
  road r;
  init_road(&r);
  simulate_traffic(&r);
  return 0;
}