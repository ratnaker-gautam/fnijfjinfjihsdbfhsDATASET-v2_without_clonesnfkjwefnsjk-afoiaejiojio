//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 3
#define MAX_PASSENGERS 10

typedef struct {
  int floor;
  bool up;
} Request;

typedef struct {
  int id;
  int floor;
  bool up;
  pthread_t thread;
} Elevator;

typedef struct {
  Request requests[MAX_FLOORS];
  sem_t sem;
} Floor;

Floor floors[MAX_FLOORS];
Elevator elevators[MAX_ELEVATORS];

void init_sim() {
  for (int i = 0; i < MAX_FLOORS; i++) {
    sem_init(&floors[i].sem, 0, 0);
  }
}

void *elevator_thread(void *arg) {
  Elevator *elevator = (Elevator *)arg;
  while (true) {
    // Wait for a request
    for (int i = 0; i < MAX_FLOORS; i++) {
      sem_wait(&floors[i].sem);
      if (floors[i].requests[elevator->id].floor != -1) {
        elevator->floor = floors[i].requests[elevator->id].floor;
        elevator->up = floors[i].requests[elevator->id].up;
        floors[i].requests[elevator->id].floor = -1;
        break;
      }
    }

    // Move to the requested floor
    while (elevator->floor != elevator->id) {
      if (elevator->up) {
        elevator->floor++;
      } else {
        elevator->floor--;
      }
      sleep(1);
    }

    // Open the doors and let the passengers out
    printf("Elevator %d has arrived at floor %d\n", elevator->id, elevator->floor);
    sleep(1);

    // Close the doors and move on
    printf("Elevator %d is leaving floor %d\n", elevator->id, elevator->floor);
  }
}

void request_elevator(int floor, bool up) {
  sem_post(&floors[floor].sem);
  floors[floor].requests[0].floor = floor;
  floors[floor].requests[0].up = up;
}

int main() {
  init_sim();

  // Start the elevator threads
  for (int i = 0; i < MAX_ELEVATORS; i++) {
    elevators[i].id = i;
    elevators[i].floor = 0;
    elevators[i].up = true;
    pthread_create(&elevators[i].thread, NULL, elevator_thread, &elevators[i]);
  }

  // Simulate passengers requesting elevators
  while (true) {
    int floor = rand() % MAX_FLOORS;
    bool up = rand() % 2;
    request_elevator(floor, up);
    sleep(1);
  }

  return 0;
}