//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2

typedef enum {
  UP,
  DOWN,
  IDLE
} ElevatorState;

typedef struct {
  int floor;
  ElevatorState state;
} Elevator;

typedef struct {
  int floor;
  bool up;
} Request;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

Elevator elevators[NUM_ELEVATORS];
Request requests[NUM_FLOORS];

void* elevator_thread(void* arg) {
  int id = (int) arg;
  while (true) {
    pthread_mutex_lock(&mutex);
    while (elevators[id].state == IDLE) {
      pthread_cond_wait(&cond, &mutex);
    }
    if (elevators[id].state == UP) {
      for (int i = elevators[id].floor + 1; i < NUM_FLOORS; i++) {
        if (requests[i].up) {
          elevators[id].floor = i;
          requests[i].up = false;
          break;
        }
      }
    } else {
      for (int i = elevators[id].floor - 1; i >= 0; i--) {
        if (!requests[i].up) {
          elevators[id].floor = i;
          requests[i].up = true;
          break;
        }
      }
    }
    elevators[id].state = IDLE;
    pthread_cond_broadcast(&cond);
    pthread_mutex_unlock(&mutex);
  }
  return NULL;
}

void* request_thread(void* arg) {
  int floor = (int) arg;
  while (true) {
    pthread_mutex_lock(&mutex);
    if (elevators[0].state == IDLE && elevators[0].floor == floor) {
      requests[floor].up = true;
      pthread_cond_signal(&cond);
    } else if (elevators[1].state == IDLE && elevators[1].floor == floor) {
      requests[floor].up = false;
      pthread_cond_signal(&cond);
    } else {
      if (floor < elevators[0].floor && floor < elevators[1].floor) {
        requests[floor].up = false;
      } else {
        requests[floor].up = true;
      }
    }
    pthread_mutex_unlock(&mutex);
    sleep(1);
  }
  return NULL;
}

int main() {
  pthread_t elevator_threads[NUM_ELEVATORS];
  pthread_t request_threads[NUM_FLOORS];

  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].floor = 0;
    elevators[i].state = IDLE;
    pthread_create(&elevator_threads[i], NULL, elevator_thread, (void*) i);
  }

  for (int i = 0; i < NUM_FLOORS; i++) {
    requests[i].floor = i;
    requests[i].up = false;
    pthread_create(&request_threads[i], NULL, request_thread, (void*) i);
  }

  pthread_join(elevator_threads[0], NULL);
  pthread_join(elevator_threads[1], NULL);

  return 0;
}