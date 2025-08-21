//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define NUM_PERSONS 100

typedef struct {
  int floor;
  int destination;
} Person;

typedef struct {
  int current_floor;
  int direction;
  Person* passengers[NUM_FLOORS];
  int num_passengers;
} Elevator;

Elevator elevators[NUM_ELEVATORS];

pthread_mutex_t elevator_locks[NUM_ELEVATORS];

pthread_cond_t elevator_conds[NUM_ELEVATORS];

Person persons[NUM_PERSONS];

void* person_thread(void* arg) {
  Person* person = (Person*)arg;

  while (1) {
    // Request an elevator
    int elevator_index = rand() % NUM_ELEVATORS;
    pthread_mutex_lock(&elevator_locks[elevator_index]);
    while (elevators[elevator_index].num_passengers == NUM_FLOORS) {
      pthread_cond_wait(&elevator_conds[elevator_index], &elevator_locks[elevator_index]);
    }

    // Board the elevator
    elevators[elevator_index].passengers[elevators[elevator_index].num_passengers] = person;
    elevators[elevator_index].num_passengers++;

    // Signal the elevator to move
    pthread_cond_signal(&elevator_conds[elevator_index]);
    pthread_mutex_unlock(&elevator_locks[elevator_index]);

    // Wait until the elevator reaches the destination floor
    while (elevators[elevator_index].current_floor != person->destination) {
      sleep(1);
    }

    // Exit the elevator
    elevators[elevator_index].passengers[elevators[elevator_index].num_passengers - 1] = NULL;
    elevators[elevator_index].num_passengers--;

    // Signal the elevator to continue moving
    pthread_cond_signal(&elevator_conds[elevator_index]);
  }

  return NULL;
}

void* elevator_thread(void* arg) {
  int elevator_index = (int)arg;

  while (1) {
    // Wait for a request
    pthread_mutex_lock(&elevator_locks[elevator_index]);
    while (elevators[elevator_index].num_passengers == 0) {
      pthread_cond_wait(&elevator_conds[elevator_index], &elevator_locks[elevator_index]);
    }

    // Move the elevator to the next floor
    if (elevators[elevator_index].direction == 1) {
      elevators[elevator_index].current_floor++;
    } else {
      elevators[elevator_index].current_floor--;
    }

    // Check if any passengers need to exit
    for (int i = 0; i < NUM_FLOORS; i++) {
      if (elevators[elevator_index].passengers[i] != NULL && elevators[elevator_index].current_floor == elevators[elevator_index].passengers[i]->destination) {
        elevators[elevator_index].passengers[i] = NULL;
        elevators[elevator_index].num_passengers--;
      }
    }

    // Check if the elevator has reached its destination floor
    if (elevators[elevator_index].num_passengers == 0) {
      elevators[elevator_index].direction = -elevators[elevator_index].direction;
    }

    // Signal any waiting persons that the elevator is ready
    pthread_cond_signal(&elevator_conds[elevator_index]);
    pthread_mutex_unlock(&elevator_locks[elevator_index]);
  }

  return NULL;
}

int main() {
  // Initialize the elevators
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].current_floor = 0;
    elevators[i].direction = 1;
    elevators[i].num_passengers = 0;

    pthread_mutex_init(&elevator_locks[i], NULL);
    pthread_cond_init(&elevator_conds[i], NULL);
  }

  // Initialize the persons
  for (int i = 0; i < NUM_PERSONS; i++) {
    persons[i].floor = rand() % NUM_FLOORS;
    persons[i].destination = rand() % NUM_FLOORS;
  }

  // Create the person threads
  pthread_t person_threads[NUM_PERSONS];
  for (int i = 0; i < NUM_PERSONS; i++) {
    pthread_create(&person_threads[i], NULL, person_thread, &persons[i]);
  }

  // Create the elevator threads
  pthread_t elevator_threads[NUM_ELEVATORS];
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_create(&elevator_threads[i], NULL, elevator_thread, (void*)i);
  }

  // Join the threads
  for (int i = 0; i < NUM_PERSONS; i++) {
    pthread_join(person_threads[i], NULL);
  }

  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_join(elevator_threads[i], NULL);
  }

  return 0;
}