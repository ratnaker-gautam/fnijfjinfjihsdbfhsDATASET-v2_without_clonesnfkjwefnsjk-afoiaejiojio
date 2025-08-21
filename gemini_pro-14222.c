//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define NUM_PASSENGERS 100

typedef struct {
  int floor;
  int destination;
} Passenger;

typedef struct {
  int id;
  int current_floor;
  int direction;
  Passenger* passengers[NUM_FLOORS];
} Elevator;

Elevator elevators[NUM_ELEVATORS];
Passenger passengers[NUM_PASSENGERS];
pthread_mutex_t mutex;

void init() {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].id = i;
    elevators[i].current_floor = 0;
    elevators[i].direction = 1;
    for (int j = 0; j < NUM_FLOORS; j++) {
      elevators[i].passengers[j] = NULL;
    }
  }

  for (int i = 0; i < NUM_PASSENGERS; i++) {
    passengers[i].floor = rand() % NUM_FLOORS;
    passengers[i].destination = rand() % NUM_FLOORS;
  }

  pthread_mutex_init(&mutex, NULL);
}

void* elevator_thread(void* arg) {
  Elevator* elevator = (Elevator*)arg;

  while (1) {
    // Check if there are any passengers waiting on the current floor
    pthread_mutex_lock(&mutex);
    for (int i = 0; i < NUM_PASSENGERS; i++) {
      if (passengers[i].floor == elevator->current_floor && passengers[i].destination != elevator->current_floor) {
        // Add the passenger to the elevator
        elevators[elevator->id].passengers[passengers[i].floor] = &passengers[i];
        printf("Passenger %d enters elevator %d on floor %d\n", i, elevator->id, elevator->current_floor);
      }
    }
    pthread_mutex_unlock(&mutex);

    // Move the elevator up or down one floor
    if (elevator->direction == 1) {
      elevator->current_floor++;
      if (elevator->current_floor == NUM_FLOORS - 1) {
        elevator->direction = -1;
      }
    } else {
      elevator->current_floor--;
      if (elevator->current_floor == 0) {
        elevator->direction = 1;
      }
    }

    // Check if there are any passengers waiting to get off on the current floor
    pthread_mutex_lock(&mutex);
    for (int i = 0; i < NUM_FLOORS; i++) {
      if (elevators[elevator->id].passengers[i] != NULL && elevators[elevator->id].passengers[i]->destination == elevator->current_floor) {
        // Remove the passenger from the elevator
        printf("Passenger %d exits elevator %d on floor %d\n", elevators[elevator->id].passengers[i]->floor, elevator->id, elevator->current_floor);
        elevators[elevator->id].passengers[i] = NULL;
      }
    }
    pthread_mutex_unlock(&mutex);
  }

  return NULL;
}

int main() {
  init();

  // Create threads for each elevator
  pthread_t threads[NUM_ELEVATORS];
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_create(&threads[i], NULL, elevator_thread, &elevators[i]);
  }

  // Join threads
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_join(threads[i], NULL);
  }

  return 0;
}