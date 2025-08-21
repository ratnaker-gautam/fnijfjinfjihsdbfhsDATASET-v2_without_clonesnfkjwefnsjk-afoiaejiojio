//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Elevator status
#define IDLE 0
#define UP 1
#define DOWN 2

// Thread IDs
#define PASSENGER 0
#define ELEVATOR 1

// Request states
#define NO_REQUEST 0
#define REQUEST_IN 1
#define REQUEST_OUT 2

// Elevator data
struct elevator {
  int status;
  int current_floor;
  int destination_floor;
  int num_passengers;
  pthread_mutex_t mutex;
  pthread_cond_t cond;
};

// Passenger data
struct passenger {
  int id;
  int current_floor;
  int destination_floor;
  int state;
  pthread_mutex_t mutex;
  pthread_cond_t cond;
};

// Elevator thread
void *elevator_thread(void *arg) {
  struct elevator *elevator = (struct elevator *)arg;

  while (1) {
    // Lock the elevator mutex
    pthread_mutex_lock(&elevator->mutex);

    // Wait for a passenger request
    while (elevator->status == IDLE) {
      pthread_cond_wait(&elevator->cond, &elevator->mutex);
    }

    // Update the elevator status
    elevator->status = UP;

    // Serve the passenger request
    while (elevator->current_floor != elevator->destination_floor) {
      // Move the elevator up or down
      if (elevator->current_floor < elevator->destination_floor) {
        elevator->current_floor++;
      } else {
        elevator->current_floor--;
      }

      // Sleep for a bit to simulate movement
      usleep(100000);
    }

    // Open the elevator doors
    printf("Elevator opened on floor %d\n", elevator->current_floor);

    // Wait for the passenger to get on or off
    while (elevator->num_passengers != 0) {
      pthread_cond_wait(&elevator->cond, &elevator->mutex);
    }

    // Close the elevator doors
    printf("Elevator closed on floor %d\n", elevator->current_floor);

    // Update the elevator status
    elevator->status = IDLE;

    // Unlock the elevator mutex
    pthread_mutex_unlock(&elevator->mutex);
  }

  return NULL;
}

// Passenger thread
void *passenger_thread(void *arg) {
  struct passenger *passenger = (struct passenger *)arg;

  // Lock the passenger mutex
  pthread_mutex_lock(&passenger->mutex);

  // Wait for the elevator to arrive
  while (passenger->state != REQUEST_IN) {
    pthread_cond_wait(&passenger->cond, &passenger->mutex);
  }

  // Get on the elevator
  printf("Passenger %d got on the elevator on floor %d\n", passenger->id, passenger->current_floor);

  // Sleep for a bit to simulate the passenger riding the elevator
  usleep(100000);

  // Get off the elevator
  printf("Passenger %d got off the elevator on floor %d\n", passenger->id, passenger->destination_floor);

  // Update the passenger state
  passenger->state = NO_REQUEST;

  // Unlock the passenger mutex
  pthread_mutex_unlock(&passenger->mutex);

  return NULL;
}

int main() {
  // Initialize the elevator
  struct elevator elevator;
  elevator.status = IDLE;
  elevator.current_floor = 1;
  elevator.destination_floor = 0;
  elevator.num_passengers = 0;
  pthread_mutex_init(&elevator.mutex, NULL);
  pthread_cond_init(&elevator.cond, NULL);

  // Initialize the passengers
  struct passenger passengers[5];
  for (int i = 0; i < 5; i++) {
    passengers[i].id = i;
    passengers[i].current_floor = rand() % 10;
    passengers[i].destination_floor = rand() % 10;
    passengers[i].state = NO_REQUEST;
    pthread_mutex_init(&passengers[i].mutex, NULL);
    pthread_cond_init(&passengers[i].cond, NULL);
  }

  // Create the elevator thread
  pthread_t elevator_tid;
  pthread_create(&elevator_tid, NULL, elevator_thread, &elevator);

  // Create the passenger threads
  pthread_t passenger_tids[5];
  for (int i = 0; i < 5; i++) {
    pthread_create(&passenger_tids[i], NULL, passenger_thread, &passengers[i]);
  }

  // Join the threads
  for (int i = 0; i < 5; i++) {
    pthread_join(passenger_tids[i], NULL);
  }
  pthread_join(elevator_tid, NULL);

  // Destroy the mutexes and condition variables
  pthread_mutex_destroy(&elevator.mutex);
  pthread_cond_destroy(&elevator.cond);
  for (int i = 0; i < 5; i++) {
    pthread_mutex_destroy(&passengers[i].mutex);
    pthread_cond_destroy(&passengers[i].cond);
  }

  return 0;
}