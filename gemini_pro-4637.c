//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2

typedef struct {
  int id;
  int current_floor;
  int destination_floor;
  pthread_mutex_t lock;
} elevator_t;

typedef struct {
  int floor;
  int up_requests;
  int down_requests;
  pthread_mutex_t lock;
} floor_t;

elevator_t elevators[NUM_ELEVATORS];
floor_t floors[NUM_FLOORS];

pthread_t elevator_threads[NUM_ELEVATORS];
pthread_t floor_threads[NUM_FLOORS];

void *elevator_thread(void *arg) {
  elevator_t *elevator = (elevator_t *)arg;

  while (1) {
    // Check if there are any requests on the current floor.
    pthread_mutex_lock(&floors[elevator->current_floor].lock);
    if (floors[elevator->current_floor].up_requests > 0 || floors[elevator->current_floor].down_requests > 0) {
      // Pick up passengers.
      floors[elevator->current_floor].up_requests = 0;
      floors[elevator->current_floor].down_requests = 0;
      pthread_mutex_unlock(&floors[elevator->current_floor].lock);

      // Update the elevator's destination floor.
      elevator->destination_floor = -1;
      for (int i = 0; i < NUM_FLOORS; i++) {
        if (i != elevator->current_floor) {
          pthread_mutex_lock(&floors[i].lock);
          if (floors[i].up_requests > 0 || floors[i].down_requests > 0) {
            elevator->destination_floor = i;
            break;
          }
          pthread_mutex_unlock(&floors[i].lock);
        }
      }
    } else {
      pthread_mutex_unlock(&floors[elevator->current_floor].lock);
    }

    // Move the elevator to the next floor.
    if (elevator->destination_floor != -1) {
      if (elevator->destination_floor > elevator->current_floor) {
        elevator->current_floor++;
      } else if (elevator->destination_floor < elevator->current_floor) {
        elevator->current_floor--;
      }
    }
  }

  return NULL;
}

void *floor_thread(void *arg) {
  floor_t *floor = (floor_t *)arg;

  while (1) {
    // Check if there are any passengers waiting on the floor.
    pthread_mutex_lock(&floor->lock);
    if (floor->up_requests > 0 || floor->down_requests > 0) {
      // Request an elevator.
      for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_mutex_lock(&elevators[i].lock);
        if (elevators[i].destination_floor == -1) {
          elevators[i].destination_floor = floor->floor;
          pthread_mutex_unlock(&elevators[i].lock);
          break;
        }
        pthread_mutex_unlock(&elevators[i].lock);
      }
    }
    pthread_mutex_unlock(&floor->lock);

    // Sleep for a while.
    sleep(1);
  }

  return NULL;
}

int main() {
  // Initialize the elevators.
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].id = i;
    elevators[i].current_floor = 0;
    elevators[i].destination_floor = -1;
    pthread_mutex_init(&elevators[i].lock, NULL);
  }

  // Initialize the floors.
  for (int i = 0; i < NUM_FLOORS; i++) {
    floors[i].floor = i;
    floors[i].up_requests = 0;
    floors[i].down_requests = 0;
    pthread_mutex_init(&floors[i].lock, NULL);
  }

  // Create the elevator threads.
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
  }

  // Create the floor threads.
  for (int i = 0; i < NUM_FLOORS; i++) {
    pthread_create(&floor_threads[i], NULL, floor_thread, &floors[i]);
  }

  // Join the elevator threads.
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_join(elevator_threads[i], NULL);
  }

  // Join the floor threads.
  for (int i = 0; i < NUM_FLOORS; i++) {
    pthread_join(floor_threads[i], NULL);
  }

  return 0;
}