//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2

// Elevator states
#define IDLE 0
#define MOVING 1
#define DOOR_OPEN 2

// Elevator direction
#define UP 1
#define DOWN -1

// Data structure to represent an elevator
typedef struct Elevator {
  int id;
  int state;
  int direction;
  int current_floor;
  int destination_floor;
  pthread_mutex_t mutex;
} Elevator;

// Data structure to represent a floor
typedef struct Floor {
  int id;
  int num_people_waiting_up;
  int num_people_waiting_down;
} Floor;

// Global variables
Elevator elevators[NUM_ELEVATORS];
Floor floors[NUM_FLOORS];
pthread_mutex_t floors_mutex;

// Function to initialize the elevators
void init_elevators() {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].id = i;
    elevators[i].state = IDLE;
    elevators[i].direction = UP;
    elevators[i].current_floor = 0;
    elevators[i].destination_floor = -1;
    pthread_mutex_init(&elevators[i].mutex, NULL);
  }
}

// Function to initialize the floors
void init_floors() {
  for (int i = 0; i < NUM_FLOORS; i++) {
    floors[i].id = i;
    floors[i].num_people_waiting_up = 0;
    floors[i].num_people_waiting_down = 0;
  }
}

// Function to get the nearest elevator to a floor
Elevator* get_nearest_elevator(int floor_id, int direction) {
  Elevator* nearest_elevator = NULL;
  int min_distance = NUM_FLOORS;

  for (int i = 0; i < NUM_ELEVATORS; i++) {
    // Check if the elevator is idle or moving in the desired direction
    if (elevators[i].state == IDLE || elevators[i].direction == direction) {
      // Calculate the distance between the elevator and the floor
      int distance = abs(elevators[i].current_floor - floor_id);

      // If the distance is less than the current minimum, update the nearest elevator
      if (distance < min_distance) {
        nearest_elevator = &elevators[i];
        min_distance = distance;
      }
    }
  }

  return nearest_elevator;
}

// Function to request an elevator
int request_elevator(int floor_id, int direction) {
  pthread_mutex_lock(&floors_mutex);

  // Get the nearest elevator
  Elevator* elevator = get_nearest_elevator(floor_id, direction);

  // If no elevator is available, return -1
  if (elevator == NULL) {
    pthread_mutex_unlock(&floors_mutex);
    return -1;
  }

  // Lock the elevator's mutex
  pthread_mutex_lock(&elevator->mutex);

  // Add the floor to the elevator's list of destination floors
  elevator->destination_floor = floor_id;

  // Update the elevator's state and direction
  elevator->state = MOVING;
  elevator->direction = direction;

  // Unlock the elevator's mutex and the floors mutex
  pthread_mutex_unlock(&elevator->mutex);
  pthread_mutex_unlock(&floors_mutex);

  return elevator->id;
}

// Function to simulate the elevator movement
void* elevator_thread(void* arg) {
  Elevator* elevator = (Elevator*)arg;

  while (1) {
    // Check if the elevator is idle
    if (elevator->state == IDLE) {
      // Check if there are any people waiting on any floor
      for (int i = 0; i < NUM_FLOORS; i++) {
        if (floors[i].num_people_waiting_up > 0 || floors[i].num_people_waiting_down > 0) {
          // Request an elevator to the floor with the most people waiting
          int floor_id = -1;
          int max_people = 0;

          for (int j = 0; j < NUM_FLOORS; j++) {
            if (floors[j].num_people_waiting_up + floors[j].num_people_waiting_down > max_people) {
              floor_id = j;
              max_people = floors[j].num_people_waiting_up + floors[j].num_people_waiting_down;
            }
          }

          request_elevator(floor_id, UP);
        }
      }
    }

    // Check if the elevator is moving
    else if (elevator->state == MOVING) {
      // Move the elevator to the next floor
      elevator->current_floor += elevator->direction;

      // Check if the elevator has reached its destination floor
      if (elevator->current_floor == elevator->destination_floor) {
        // Open the elevator doors
        elevator->state = DOOR_OPEN;

        // Wait for a few seconds to allow people to get on and off the elevator
        sleep(2);

        // Close the elevator doors
        elevator->state = MOVING;

        // Reset the elevator's destination floor
        elevator->destination_floor = -1;
      }
    }

    // Sleep for a short period of time to simulate the elevator's movement
    usleep(100000);
  }

  return NULL;
}

// Main function
int main() {
  // Initialize the elevators and floors
  init_elevators();
  init_floors();

  // Create threads for each elevator
  pthread_t elevator_threads[NUM_ELEVATORS];
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
  }

  // Join the elevator threads
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_join(elevator_threads[i], NULL);
  }

  return 0;
}