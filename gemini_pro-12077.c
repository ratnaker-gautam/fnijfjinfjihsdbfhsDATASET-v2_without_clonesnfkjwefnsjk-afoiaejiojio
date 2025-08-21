//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 5
#define NUM_PASSENGERS 100

// Elevator states
#define IDLE 0
#define MOVING 1
#define DOOR_OPEN 2

// Passenger states
#define WAITING 0
#define IN_ELEVATOR 1
#define EXITING 2

// Elevator struct
typedef struct elevator {
  int id;
  int state;
  int current_floor;
  int destination_floor;
  pthread_mutex_t mutex;
  pthread_cond_t cond;
} elevator_t;

// Passenger struct
typedef struct passenger {
  int id;
  int state;
  int current_floor;
  int destination_floor;
  pthread_mutex_t mutex;
  pthread_cond_t cond;
} passenger_t;

// Global variables
elevator_t elevators[NUM_ELEVATORS];
passenger_t passengers[NUM_PASSENGERS];
pthread_mutex_t floor_mutexes[NUM_FLOORS];

// Function to initialize the elevators
void init_elevators() {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].id = i;
    elevators[i].state = IDLE;
    elevators[i].current_floor = 0;
    elevators[i].destination_floor = -1;
    pthread_mutex_init(&elevators[i].mutex, NULL);
    pthread_cond_init(&elevators[i].cond, NULL);
  }
}

// Function to initialize the passengers
void init_passengers() {
  for (int i = 0; i < NUM_PASSENGERS; i++) {
    passengers[i].id = i;
    passengers[i].state = WAITING;
    passengers[i].current_floor = rand() % NUM_FLOORS;
    passengers[i].destination_floor = rand() % NUM_FLOORS;
    pthread_mutex_init(&passengers[i].mutex, NULL);
    pthread_cond_init(&passengers[i].cond, NULL);
  }
}

// Function to initialize the floor mutexes
void init_floor_mutexes() {
  for (int i = 0; i < NUM_FLOORS; i++) {
    pthread_mutex_init(&floor_mutexes[i], NULL);
  }
}

// Function to get the nearest elevator to a given floor
elevator_t* get_nearest_elevator(int floor) {
  elevator_t* nearest_elevator = NULL;
  int min_distance = NUM_FLOORS;
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    int distance = abs(elevators[i].current_floor - floor);
    if (distance < min_distance && elevators[i].state != MOVING) {
      nearest_elevator = &elevators[i];
      min_distance = distance;
    }
  }
  return nearest_elevator;
}

// Function for the elevator thread
void* elevator_thread(void* arg) {
  elevator_t* elevator = (elevator_t*)arg;
  while (1) {
    pthread_mutex_lock(&elevator->mutex);
    while (elevator->state == IDLE) {
      pthread_cond_wait(&elevator->cond, &elevator->mutex);
    }
    pthread_mutex_unlock(&elevator->mutex);

    // Move the elevator to the destination floor
    while (elevator->current_floor != elevator->destination_floor) {
      if (elevator->current_floor < elevator->destination_floor) {
        elevator->current_floor++;
      } else {
        elevator->current_floor--;
      }
      sleep(1);
    }

    // Open the elevator doors
    elevator->state = DOOR_OPEN;
    sleep(1);

    // Let the passengers in and out of the elevator
    for (int i = 0; i < NUM_PASSENGERS; i++) {
      pthread_mutex_lock(&passengers[i].mutex);
      if (passengers[i].state == WAITING && passengers[i].current_floor == elevator->current_floor) {
        passengers[i].state = IN_ELEVATOR;
        passengers[i].destination_floor = elevator->destination_floor;
        pthread_cond_signal(&passengers[i].cond);
      } else if (passengers[i].state == IN_ELEVATOR && passengers[i].destination_floor == elevator->current_floor) {
        passengers[i].state = EXITING;
        pthread_cond_signal(&passengers[i].cond);
      }
      pthread_mutex_unlock(&passengers[i].mutex);
    }

    // Close the elevator doors
    elevator->state = MOVING;
    sleep(1);

    // Move the elevator to the next destination floor
    elevator->destination_floor = -1;
    for (int i = 0; i < NUM_PASSENGERS; i++) {
      pthread_mutex_lock(&passengers[i].mutex);
      if (passengers[i].state == IN_ELEVATOR) {
        if (elevator->destination_floor == -1 || elevator->destination_floor > passengers[i].destination_floor) {
          elevator->destination_floor = passengers[i].destination_floor;
        }
      }
      pthread_mutex_unlock(&passengers[i].mutex);
    }

    // If there are no more passengers to serve, go to the idle state
    if (elevator->destination_floor == -1) {
      elevator->state = IDLE;
    }
  }
}

// Function for the passenger thread
void* passenger_thread(void* arg) {
  passenger_t* passenger = (passenger_t*)arg;
  while (1) {
    pthread_mutex_lock(&passenger->mutex);
    while (passenger->state == WAITING) {
      pthread_cond_wait(&passenger->cond, &passenger->mutex);
    }
    pthread_mutex_unlock(&passenger->mutex);

    // Get the nearest elevator
    elevator_t* elevator = get_nearest_elevator(passenger->current_floor);

    // Wait for the elevator to arrive
    pthread_mutex_lock(&floor_mutexes[passenger->current_floor]);
    while (elevator->current_floor != passenger->current_floor) {
      pthread_cond_wait(&passenger->cond, &floor_mutexes[passenger->current_floor]);
    }
    pthread_mutex_unlock(&floor_mutexes[passenger->current_floor]);

    // Get in the elevator
    pthread_mutex_lock(&elevator->mutex);
    passenger->state = IN_ELEVATOR;
    pthread_cond_signal(&elevator->cond);
    pthread_mutex_unlock(&elevator->mutex);

    // Wait until the elevator reaches the destination floor
    pthread_mutex_lock(&passenger->mutex);
    while (passenger->state == IN_ELEVATOR) {
      pthread_cond_wait(&passenger->cond, &passenger->mutex);
    }
    pthread_mutex_unlock(&passenger->mutex);

    // Get out of the elevator
    pthread_mutex_lock(&floor_mutexes[passenger->destination_floor]);
    passenger->state = WAITING;
    pthread_cond_broadcast(&floor_mutexes[passenger->destination_floor]);
    pthread_mutex_unlock(&floor_mutexes[passenger->destination_floor]);
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the elevators, passengers, and floor mutexes
  init_elevators();
  init_passengers();
  init_floor_mutexes();

  // Create the elevator threads
  pthread_t elevator_threads[NUM_ELEVATORS];
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
  }

  // Create the passenger threads
  pthread_t passenger_threads[NUM_PASSENGERS];
  for (int i = 0; i < NUM_PASSENGERS; i++) {
    pthread_create(&passenger_threads[i], NULL, passenger_thread, &passengers[i]);
  }

  // Join the elevator and passenger threads
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_join(elevator_threads[i], NULL);
  }
  for (int i = 0; i < NUM_PASSENGERS; i++) {
    pthread_join(passenger_threads[i], NULL);
  }

  return 0;
}