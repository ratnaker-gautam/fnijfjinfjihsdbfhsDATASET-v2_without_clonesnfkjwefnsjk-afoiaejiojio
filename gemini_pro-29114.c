//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_CAPACITY 10

typedef struct {
  int floor;
  int direction;
  int num_passengers;
  pthread_mutex_t lock;
  pthread_cond_t cond;
} elevator_t;

elevator_t elevators[NUM_ELEVATORS];

void *elevator_thread(void *arg) {
  elevator_t *elevator = (elevator_t *)arg;

  while (true) {
    // Wait for passengers to board
    pthread_mutex_lock(&elevator->lock);
    while (elevator->num_passengers == 0) {
      pthread_cond_wait(&elevator->cond, &elevator->lock);
    }
    pthread_mutex_unlock(&elevator->lock);

    // Move the elevator
    while (elevator->floor != elevator->direction) {
      if (elevator->floor < elevator->direction) {
        elevator->floor++;
      } else {
        elevator->floor--;
      }
      usleep(100000);
    }

    // Let passengers exit
    pthread_mutex_lock(&elevator->lock);
    elevator->num_passengers = 0;
    pthread_cond_broadcast(&elevator->cond);
    pthread_mutex_unlock(&elevator->lock);
  }

  return NULL;
}

int main() {
  // Initialize elevators
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].floor = 0;
    elevators[i].direction = 0;
    elevators[i].num_passengers = 0;
    pthread_mutex_init(&elevators[i].lock, NULL);
    pthread_cond_init(&elevators[i].cond, NULL);
  }

  // Create elevator threads
  pthread_t elevator_threads[NUM_ELEVATORS];
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
  }

  // Main loop
  while (true) {
    // Get passenger input
    int floor, direction;
    printf("Enter floor: ");
    scanf("%d", &floor);
    printf("Enter direction: ");
    scanf("%d", &direction);

    // Find the closest elevator
    int closest_elevator = -1;
    int closest_distance = NUM_FLOORS;
    for (int i = 0; i < NUM_ELEVATORS; i++) {
      int distance = abs(elevators[i].floor - floor);
      if (distance < closest_distance) {
        closest_elevator = i;
        closest_distance = distance;
      }
    }

    // Wait for the elevator to arrive
    pthread_mutex_lock(&elevators[closest_elevator].lock);
    while (elevators[closest_elevator].floor != floor || elevators[closest_elevator].direction != direction) {
      pthread_cond_wait(&elevators[closest_elevator].cond, &elevators[closest_elevator].lock);
    }

    // Board the elevator
    elevators[closest_elevator].num_passengers++;
    pthread_cond_signal(&elevators[closest_elevator].cond);
    pthread_mutex_unlock(&elevators[closest_elevator].lock);

    // Wait for the elevator to reach the destination
    pthread_mutex_lock(&elevators[closest_elevator].lock);
    while (elevators[closest_elevator].floor != direction) {
      pthread_cond_wait(&elevators[closest_elevator].cond, &elevators[closest_elevator].lock);
    }
    pthread_cond_signal(&elevators[closest_elevator].cond);
    pthread_mutex_unlock(&elevators[closest_elevator].lock);
  }

  // Join elevator threads
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_join(elevator_threads[i], NULL);
  }

  return 0;
}