//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define MAX_PASSENGERS 10

// Passenger struct
typedef struct {
  int floor;
  int destination;
} passenger_t;

// Elevator struct
typedef struct {
  int current_floor;
  int direction;
  pthread_mutex_t mutex;
  sem_t semaphore;
  passenger_t passengers[MAX_PASSENGERS];
  int num_passengers;
} elevator_t;

// Global variables
elevator_t elevators[NUM_ELEVATORS];
sem_t floor_semaphores[NUM_FLOORS];
pthread_t passenger_threads[MAX_PASSENGERS];
pthread_t elevator_threads[NUM_ELEVATORS];

// Function declarations
void *passenger_thread(void *arg);
void *elevator_thread(void *arg);
void initialize();
void cleanup();

// Main function
int main() {
  initialize();

  // Create passenger threads
  for (int i = 0; i < MAX_PASSENGERS; i++) {
    passenger_t passenger = {rand() % NUM_FLOORS, rand() % NUM_FLOORS};
    pthread_create(&passenger_threads[i], NULL, passenger_thread, &passenger);
  }

  // Create elevator threads
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
  }

  // Join passenger threads
  for (int i = 0; i < MAX_PASSENGERS; i++) {
    pthread_join(passenger_threads[i], NULL);
  }

  // Join elevator threads
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_join(elevator_threads[i], NULL);
  }

  cleanup();

  return 0;
}

// Passenger thread function
void *passenger_thread(void *arg) {
  passenger_t *passenger = (passenger_t *)arg;

  // Wait for the floor semaphore
  sem_wait(&floor_semaphores[passenger->floor]);

  // Find the closest elevator
  int closest_elevator = -1;
  int min_distance = NUM_FLOORS;
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    int distance = abs(elevators[i].current_floor - passenger->floor);
    if (distance < min_distance) {
      min_distance = distance;
      closest_elevator = i;
    }
  }

  // Wait for the elevator semaphore
  sem_wait(&elevators[closest_elevator].semaphore);

  // Lock the elevator mutex
  pthread_mutex_lock(&elevators[closest_elevator].mutex);

  // Add the passenger to the elevator
  elevators[closest_elevator].passengers[elevators[closest_elevator].num_passengers] = *passenger;
  elevators[closest_elevator].num_passengers++;

  // Unlock the elevator mutex
  pthread_mutex_unlock(&elevators[closest_elevator].mutex);

  // Signal the elevator semaphore
  sem_post(&elevators[closest_elevator].semaphore);

  // Wait for the elevator to reach the destination floor
  while (elevators[closest_elevator].current_floor != passenger->destination) {
    sleep(1);
  }

  // Exit the elevator
  pthread_mutex_lock(&elevators[closest_elevator].mutex);

  for (int i = 0; i < elevators[closest_elevator].num_passengers; i++) {
    if (elevators[closest_elevator].passengers[i].destination == passenger->destination) {
      elevators[closest_elevator].passengers[i] = elevators[closest_elevator].passengers[elevators[closest_elevator].num_passengers - 1];
      elevators[closest_elevator].num_passengers--;
      break;
    }
  }

  // Unlock the elevator mutex
  pthread_mutex_unlock(&elevators[closest_elevator].mutex);

  // Signal the floor semaphore
  sem_post(&floor_semaphores[passenger->destination]);

  return NULL;
}

// Elevator thread function
void *elevator_thread(void *arg) {
  elevator_t *elevator = (elevator_t *)arg;

  while (1) {
    // Lock the elevator mutex
    pthread_mutex_lock(&elevator->mutex);

    // Check if there are any passengers on the elevator
    if (elevator->num_passengers == 0) {
      // Wait for a passenger to enter the elevator
      sem_wait(&elevator->semaphore);
    }

    // Unlock the elevator mutex
    pthread_mutex_unlock(&elevator->mutex);

    // Move the elevator to the next floor
    if (elevator->direction == 1) {
      elevator->current_floor++;
    } else {
      elevator->current_floor--;
    }

    // Check if the elevator has reached the top or bottom floor
    if (elevator->current_floor == 0 || elevator->current_floor == NUM_FLOORS - 1) {
      elevator->direction *= -1;
    }

    // Check if there are any passengers who want to get off the elevator
    pthread_mutex_lock(&elevator->mutex);

    for (int i = 0; i < elevator->num_passengers; i++) {
      if (elevator->passengers[i].destination == elevator->current_floor) {
        elevator->passengers[i] = elevator->passengers[elevator->num_passengers - 1];
        elevator->num_passengers--;
      }
    }

    // Unlock the elevator mutex
    pthread_mutex_unlock(&elevator->mutex);

    // Signal the floor semaphore for the current floor
    sem_post(&floor_semaphores[elevator->current_floor]);

    // Sleep for 1 second
    sleep(1);
  }

  return NULL;
}

// Initialize the simulation
void initialize() {
  // Initialize the floor semaphores
  for (int i = 0; i < NUM_FLOORS; i++) {
    sem_init(&floor_semaphores[i], 0, 1);
  }

  // Initialize the elevators
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].current_floor = 0;
    elevators[i].direction = 1;
    pthread_mutex_init(&elevators[i].mutex, NULL);
    sem_init(&elevators[i].semaphore, 0, 0);
    elevators[i].num_passengers = 0;
  }
}

// Cleanup the simulation
void cleanup() {
  // Destroy the floor semaphores
  for (int i = 0; i < NUM_FLOORS; i++) {
    sem_destroy(&floor_semaphores[i]);
  }

  // Destroy the elevator mutexes and semaphores
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_mutex_destroy(&elevators[i].mutex);
    sem_destroy(&elevators[i].semaphore);
  }
}