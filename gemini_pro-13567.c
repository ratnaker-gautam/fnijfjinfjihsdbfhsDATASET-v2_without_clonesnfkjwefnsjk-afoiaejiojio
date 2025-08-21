//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 4
#define MAX_CAPACITY 5

typedef struct {
  int floor;
  int direction;
  int num_passengers;
} Elevator;

typedef struct {
  int floor;
  int destination;
} Passenger;

sem_t elevator_sems[NUM_ELEVATORS];
sem_t passenger_sems[NUM_FLOORS];
pthread_mutex_t elevator_locks[NUM_ELEVATORS];
pthread_mutex_t passenger_locks[NUM_FLOORS];

Elevator elevators[NUM_ELEVATORS];
Passenger passengers[NUM_FLOORS][MAX_CAPACITY];

void* elevator_thread(void* arg) {
  int id = *(int*)arg;
  while (1) {
    // Wait for a passenger to call the elevator
    sem_wait(&elevator_sems[id]);
    // Lock the elevator
    pthread_mutex_lock(&elevator_locks[id]);
    // Get the passenger's destination
    Passenger passenger = passengers[elevators[id].floor][0];
    // Add the passenger to the elevator
    elevators[id].num_passengers++;
    passengers[elevators[id].floor][0] = passengers[elevators[id].floor][elevators[id].num_passengers - 1];
    // Unlock the elevator
    pthread_mutex_unlock(&elevator_locks[id]);
    // Move the elevator to the passenger's destination
    while (elevators[id].floor != passenger.destination) {
      if (passenger.destination > elevators[id].floor) {
        elevators[id].floor++;
      } else {
        elevators[id].floor--;
      }
      sleep(1);
    }
    // Lock the elevator
    pthread_mutex_lock(&elevator_locks[id]);
    // Remove the passenger from the elevator
    elevators[id].num_passengers--;
    // Unlock the elevator
    pthread_mutex_unlock(&elevator_locks[id]);
    // Signal the passenger that the elevator has arrived
    sem_post(&passenger_sems[passenger.floor]);
  }
  return NULL;
}

void* passenger_thread(void* arg) {
  int id = *(int*)arg;
  while (1) {
    // Lock the floor
    pthread_mutex_lock(&passenger_locks[id]);
    // Wait for an elevator to arrive
    sem_wait(&passenger_sems[id]);
    // Get a random destination
    int destination = rand() % NUM_FLOORS;
    // Add the passenger to the elevator
    passengers[id][elevators[id].num_passengers] = (Passenger){id, destination};
    // Signal the elevator that a passenger is waiting
    sem_post(&elevator_sems[id]);
    // Unlock the floor
    pthread_mutex_unlock(&passenger_locks[id]);
    // Wait for the elevator to arrive at the destination
    sem_wait(&passenger_sems[destination]);
  }
  return NULL;
}

int main() {
  // Initialize the elevators
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].floor = 0;
    elevators[i].direction = 1;
    elevators[i].num_passengers = 0;
    sem_init(&elevator_sems[i], 0, 0);
    pthread_mutex_init(&elevator_locks[i], NULL);
  }

  // Initialize the passengers
  for (int i = 0; i < NUM_FLOORS; i++) {
    for (int j = 0; j < MAX_CAPACITY; j++) {
      passengers[i][j].floor = i;
      passengers[i][j].destination = -1;
    }
    sem_init(&passenger_sems[i], 0, 0);
    pthread_mutex_init(&passenger_locks[i], NULL);
  }

  // Create the elevator threads
  pthread_t elevator_threads[NUM_ELEVATORS];
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_create(&elevator_threads[i], NULL, elevator_thread, &i);
  }

  // Create the passenger threads
  pthread_t passenger_threads[NUM_FLOORS * MAX_CAPACITY];
  for (int i = 0; i < NUM_FLOORS * MAX_CAPACITY; i++) {
    pthread_create(&passenger_threads[i], NULL, passenger_thread, &i);
  }

  // Join the elevator threads
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_join(elevator_threads[i], NULL);
  }

  // Join the passenger threads
  for (int i = 0; i < NUM_FLOORS * MAX_CAPACITY; i++) {
    pthread_join(passenger_threads[i], NULL);
  }

  return 0;
}