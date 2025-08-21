//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 4
#define MAX_PASSENGERS 20

// Elevator states
#define IDLE 0
#define MOVING 1
#define OPENING 2
#define CLOSING 3

// Passenger states
#define WAITING 0
#define BOARDING 1
#define IN_ELEVATOR 2
#define EXITING 3

// Thread function prototypes
void *elevator_thread(void *arg);
void *passenger_thread(void *arg);

// Global variables
int num_floors = 10;
int num_elevators = 4;
int num_passengers = 20;
int elevator_states[MAX_ELEVATORS];
int passenger_states[MAX_PASSENGERS];
int elevator_current_floor[MAX_ELEVATORS];
int elevator_destination_floor[MAX_ELEVATORS];
int passenger_current_floor[MAX_PASSENGERS];
int passenger_destination_floor[MAX_PASSENGERS];

// Mutexes
pthread_mutex_t elevator_mutex[MAX_ELEVATORS];
pthread_mutex_t passenger_mutex[MAX_PASSENGERS];

// Condition variables
pthread_cond_t elevator_cond[MAX_ELEVATORS];
pthread_cond_t passenger_cond[MAX_PASSENGERS];

// Main function
int main() {
  // Initialize elevator states
  for (int i = 0; i < MAX_ELEVATORS; i++) {
    elevator_states[i] = IDLE;
    elevator_current_floor[i] = 0;
    elevator_destination_floor[i] = 0;
  }

  // Initialize passenger states
  for (int i = 0; i < MAX_PASSENGERS; i++) {
    passenger_states[i] = WAITING;
    passenger_current_floor[i] = rand() % num_floors;
    passenger_destination_floor[i] = rand() % num_floors;
  }

  // Create elevator threads
  pthread_t elevator_threads[MAX_ELEVATORS];
  for (int i = 0; i < MAX_ELEVATORS; i++) {
    pthread_create(&elevator_threads[i], NULL, elevator_thread, (void *)i);
  }

  // Create passenger threads
  pthread_t passenger_threads[MAX_PASSENGERS];
  for (int i = 0; i < MAX_PASSENGERS; i++) {
    pthread_create(&passenger_threads[i], NULL, passenger_thread, (void *)i);
  }

  // Join elevator threads
  for (int i = 0; i < MAX_ELEVATORS; i++) {
    pthread_join(elevator_threads[i], NULL);
  }

  // Join passenger threads
  for (int i = 0; i < MAX_PASSENGERS; i++) {
    pthread_join(passenger_threads[i], NULL);
  }

  return 0;
}

// Elevator thread function
void *elevator_thread(void *arg) {
  int elevator_id = (int)arg;

  while (1) {
    // Acquire elevator mutex
    pthread_mutex_lock(&elevator_mutex[elevator_id]);

    // Wait for elevator to be called
    while (elevator_states[elevator_id] == IDLE) {
      pthread_cond_wait(&elevator_cond[elevator_id], &elevator_mutex[elevator_id]);
    }

    // Set elevator state to MOVING
    elevator_states[elevator_id] = MOVING;

    // Move elevator to destination floor
    while (elevator_current_floor[elevator_id] != elevator_destination_floor[elevator_id]) {
      if (elevator_current_floor[elevator_id] < elevator_destination_floor[elevator_id]) {
        elevator_current_floor[elevator_id]++;
      } else {
        elevator_current_floor[elevator_id]--;
      }
      sleep(1);
    }

    // Set elevator state to OPENING
    elevator_states[elevator_id] = OPENING;

    // Open elevator doors
    sleep(1);

    // Set elevator state to CLOSING
    elevator_states[elevator_id] = CLOSING;

    // Close elevator doors
    sleep(1);

    // Set elevator state to IDLE
    elevator_states[elevator_id] = IDLE;

    // Signal elevator is ready for next request
    pthread_cond_signal(&elevator_cond[elevator_id]);

    // Release elevator mutex
    pthread_mutex_unlock(&elevator_mutex[elevator_id]);
  }
}

// Passenger thread function
void *passenger_thread(void *arg) {
  int passenger_id = (int)arg;

  while (1) {
    // Acquire passenger mutex
    pthread_mutex_lock(&passenger_mutex[passenger_id]);

    // Wait for passenger to be picked up
    while (passenger_states[passenger_id] == WAITING) {
      pthread_cond_wait(&passenger_cond[passenger_id], &passenger_mutex[passenger_id]);
    }

    // Set passenger state to BOARDING
    passenger_states[passenger_id] = BOARDING;

    // Board elevator
    sleep(1);

    // Set passenger state to IN_ELEVATOR
    passenger_states[passenger_id] = IN_ELEVATOR;

    // Wait for elevator to arrive at destination floor
    while (passenger_current_floor[passenger_id] != passenger_destination_floor[passenger_id]) {
      pthread_cond_wait(&passenger_cond[passenger_id], &passenger_mutex[passenger_id]);
    }

    // Set passenger state to EXITING
    passenger_states[passenger_id] = EXITING;

    // Exit elevator
    sleep(1);

    // Set passenger state to WAITING
    passenger_states[passenger_id] = WAITING;

    // Signal passenger is ready for next ride
    pthread_cond_signal(&passenger_cond[passenger_id]);

    // Release passenger mutex
    pthread_mutex_unlock(&passenger_mutex[passenger_id]);
  }
}