//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: paranoid
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

// Elevator states
#define IDLE 0
#define UP 1
#define DOWN 2

// Number of floors
#define NUM_FLOORS 10

// Number of elevators
#define NUM_ELEVATORS 3

// Elevator struct
typedef struct {
  int state;            // Current state of the elevator
  int current_floor;    // Current floor of the elevator
  int destination_floor; // Destination floor of the elevator
  pthread_mutex_t mutex; // Mutex to protect the elevator's state
  sem_t semaphore;      // Semaphore to indicate that the elevator is available
} elevator_t;

// Elevator array
elevator_t elevators[NUM_ELEVATORS];

// Passenger struct
typedef struct {
  int floor;     // Floor where the passenger is waiting
  int destination_floor; // Destination floor of the passenger
} passenger_t;

// Passenger queue
passenger_t passenger_queue[NUM_FLOORS];

// Initialize the elevators
void init_elevators() {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].state = IDLE;
    elevators[i].current_floor = 0;
    elevators[i].destination_floor = -1;
    pthread_mutex_init(&elevators[i].mutex, NULL);
    sem_init(&elevators[i].semaphore, 0, 0);
  }
}

// Initialize the passenger queue
void init_passenger_queue() {
  for (int i = 0; i < NUM_FLOORS; i++) {
    passenger_queue[i].floor = -1;
    passenger_queue[i].destination_floor = -1;
  }
}

// Get a random floor
int get_random_floor() {
  return rand() % NUM_FLOORS;
}

// Get a random destination floor
int get_random_destination_floor(int current_floor) {
  int destination_floor = rand() % NUM_FLOORS;
  while (destination_floor == current_floor) {
    destination_floor = rand() % NUM_FLOORS;
  }
  return destination_floor;
}

// Add a passenger to the passenger queue
void add_passenger_to_queue(int floor, int destination_floor) {
  for (int i = 0; i < NUM_FLOORS; i++) {
    if (passenger_queue[i].floor == -1) {
      passenger_queue[i].floor = floor;
      passenger_queue[i].destination_floor = destination_floor;
      break;
    }
  }
}

// Remove a passenger from the passenger queue
void remove_passenger_from_queue(int floor) {
  for (int i = 0; i < NUM_FLOORS; i++) {
    if (passenger_queue[i].floor == floor) {
      passenger_queue[i].floor = -1;
      passenger_queue[i].destination_floor = -1;
      break;
    }
  }
}

// Get the nearest elevator to a given floor
elevator_t* get_nearest_elevator(int floor) {
  elevator_t* nearest_elevator = NULL;
  int min_distance = NUM_FLOORS;
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    int distance = abs(elevators[i].current_floor - floor);
    if (distance < min_distance) {
      nearest_elevator = &elevators[i];
      min_distance = distance;
    }
  }
  return nearest_elevator;
}

// Move an elevator to a given floor
void move_elevator(elevator_t* elevator, int floor) {
  pthread_mutex_lock(&elevator->mutex);
  elevator->destination_floor = floor;
  pthread_mutex_unlock(&elevator->mutex);
  while (elevator->current_floor != floor) {
    if (elevator->current_floor < floor) {
      elevator->current_floor++;
    } else {
      elevator->current_floor--;
    }
    usleep(100000); // Sleep for 100 milliseconds
  }
}

// Load passengers into an elevator
void load_passengers(elevator_t* elevator) {
  pthread_mutex_lock(&elevator->mutex);
  for (int i = 0; i < NUM_FLOORS; i++) {
    if (passenger_queue[i].floor == elevator->current_floor &&
        passenger_queue[i].destination_floor != -1) {
      remove_passenger_from_queue(i);
      sem_post(&elevator->semaphore); // Signal that the elevator is available
    }
  }
  pthread_mutex_unlock(&elevator->mutex);
}

// Unload passengers from an elevator
void unload_passengers(elevator_t* elevator) {
  pthread_mutex_lock(&elevator->mutex);
  for (int i = 0; i < NUM_FLOORS; i++) {
    if (passenger_queue[i].floor == -1 &&
        passenger_queue[i].destination_floor == elevator->current_floor) {
      remove_passenger_from_queue(i);
    }
  }
  pthread_mutex_unlock(&elevator->mutex);
}

// Elevator thread function
void* elevator_thread(void* arg) {
  elevator_t* elevator = (elevator_t*)arg;
  while (1) {
    sem_wait(&elevator->semaphore); // Wait for the elevator to be available
    pthread_mutex_lock(&elevator->mutex);
    int destination_floor = elevator->destination_floor;
    pthread_mutex_unlock(&elevator->mutex);
    move_elevator(elevator, destination_floor);
    load_passengers(elevator);
    unload_passengers(elevator);
    pthread_mutex_lock(&elevator->mutex);
    elevator->destination_floor = -1;
    pthread_mutex_unlock(&elevator->mutex);
  }
  return NULL;
}

// Passenger thread function
void* passenger_thread(void* arg) {
  passenger_t* passenger = (passenger_t*)arg;
  while (1) {
    int destination_floor = get_random_destination_floor(passenger->floor);
    add_passenger_to_queue(passenger->floor, destination_floor);
    elevator_t* elevator = get_nearest_elevator(passenger->floor);
    sem_post(&elevator->semaphore); // Signal that the elevator is available
    while (passenger->floor != destination_floor) {
      usleep(100000); // Sleep for 100 milliseconds
    }
  }
  return NULL;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the elevators
  init_elevators();

  // Initialize the passenger queue
  init_passenger_queue();

  // Create the elevator threads
  pthread_t elevator_threads[NUM_ELEVATORS];
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
  }

  // Create the passenger threads
  pthread_t passenger_threads[NUM_FLOORS];
  for (int i = 0; i < NUM_FLOORS; i++) {
    pthread_create(&passenger_threads[i], NULL, passenger_thread, &passenger_queue[i]);
  }

  // Join the elevator threads
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_join(elevator_threads[i], NULL);
  }

  // Join the passenger threads
  for (int i = 0; i < NUM_FLOORS; i++) {
    pthread_join(passenger_threads[i], NULL);
  }

  return 0;
}