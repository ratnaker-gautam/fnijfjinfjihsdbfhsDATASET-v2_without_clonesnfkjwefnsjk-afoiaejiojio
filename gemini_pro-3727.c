//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_FLOORS 5
#define NUM_ELEVATORS 2
#define NUM_PEOPLE 10

typedef struct {
  int floor;
  int destination;
} Person;

typedef struct {
  int current_floor;
  int direction;
  Person* passengers[NUM_PEOPLE];
  int num_passengers;
} Elevator;

Elevator elevators[NUM_ELEVATORS];
Person people[NUM_PEOPLE];

pthread_mutex_t lock;

void init_elevators() {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].current_floor = 0;
    elevators[i].direction = 1;
    elevators[i].num_passengers = 0;
  }
}

void init_people() {
  for (int i = 0; i < NUM_PEOPLE; i++) {
    people[i].floor = rand() % NUM_FLOORS;
    people[i].destination = rand() % NUM_FLOORS;
  }
}

void* elevator_thread(void* arg) {
  Elevator* elevator = (Elevator*)arg;

  while (1) {
    // Check if there are any passengers waiting at the current floor
    pthread_mutex_lock(&lock);
    for (int i = 0; i < NUM_PEOPLE; i++) {
      if (people[i].floor == elevator->current_floor && people[i].destination != elevator->current_floor) {
        // Add the passenger to the elevator
        elevator->passengers[elevator->num_passengers] = &people[i];
        elevator->num_passengers++;

        // Remove the passenger from the list of waiting people
        people[i].floor = -1;
      }
    }
    pthread_mutex_unlock(&lock);

    // If there are no passengers, move the elevator to the next floor
    if (elevator->num_passengers == 0) {
      if (elevator->direction == 1) {
        elevator->current_floor++;
        if (elevator->current_floor == NUM_FLOORS) {
          elevator->direction = -1;
        }
      } else {
        elevator->current_floor--;
        if (elevator->current_floor == 0) {
          elevator->direction = 1;
        }
      }
    } else {
      // If there are passengers, drop off any passengers who have reached their destination
      pthread_mutex_lock(&lock);
      for (int i = 0; i < elevator->num_passengers; i++) {
        if (elevator->passengers[i]->destination == elevator->current_floor) {
          // Remove the passenger from the elevator
          for (int j = i + 1; j < elevator->num_passengers; j++) {
            elevator->passengers[j - 1] = elevator->passengers[j];
          }
          elevator->num_passengers--;

          // Add the passenger to the list of waiting people
          people[i].floor = elevator->current_floor;
        }
      }
      pthread_mutex_unlock(&lock);
    }

    // Sleep for a while
    usleep(100000);
  }

  return NULL;
}

int main() {
  // Initialize the elevators and people
  init_elevators();
  init_people();

  // Create the elevator threads
  pthread_t elevator_threads[NUM_ELEVATORS];
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
  }

  // Join the elevator threads
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_join(elevator_threads[i], NULL);
  }

  return 0;
}