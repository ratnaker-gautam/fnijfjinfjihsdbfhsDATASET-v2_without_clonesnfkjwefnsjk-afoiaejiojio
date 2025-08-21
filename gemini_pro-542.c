//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define FLOOR_COUNT 10
#define ELEVATOR_COUNT 2
#define REQUEST_COUNT 100

typedef struct {
  int floor;
  int direction;
  pthread_cond_t cond;
  pthread_mutex_t mutex;
} request_t;

typedef struct {
  int current_floor;
  int direction;
  int requests[FLOOR_COUNT];
  pthread_cond_t cond;
  pthread_mutex_t mutex;
} elevator_t;

request_t requests[REQUEST_COUNT];
elevator_t elevators[ELEVATOR_COUNT];

void init_requests() {
  for (int i = 0; i < REQUEST_COUNT; i++) {
    requests[i].floor = rand() % FLOOR_COUNT;
    requests[i].direction = rand() % 2;
    pthread_cond_init(&requests[i].cond, NULL);
    pthread_mutex_init(&requests[i].mutex, NULL);
  }
}

void init_elevators() {
  for (int i = 0; i < ELEVATOR_COUNT; i++) {
    elevators[i].current_floor = 0;
    elevators[i].direction = 1;
    for (int j = 0; j < FLOOR_COUNT; j++) {
      elevators[i].requests[j] = 0;
    }
    pthread_cond_init(&elevators[i].cond, NULL);
    pthread_mutex_init(&elevators[i].mutex, NULL);
  }
}

void *request_thread(void *arg) {
  request_t *request = (request_t *)arg;
  pthread_mutex_lock(&request->mutex);
  while (elevators[0].current_floor != request->floor || elevators[0].direction != request->direction) {
    pthread_cond_wait(&request->cond, &request->mutex);
  }
  pthread_mutex_unlock(&request->mutex);
  printf("Request from floor %d to floor %d\n", request->floor, request->direction);
  return NULL;
}

void *elevator_thread(void *arg) {
  elevator_t *elevator = (elevator_t *)arg;
  while (1) {
    pthread_mutex_lock(&elevator->mutex);
    while (elevator->requests[elevator->current_floor] == 0) {
      pthread_cond_wait(&elevator->cond, &elevator->mutex);
    }
    elevator->requests[elevator->current_floor]--;
    pthread_mutex_unlock(&elevator->mutex);
    printf("Elevator at floor %d\n", elevator->current_floor);
    if (elevator->direction == 1) {
      if (elevator->current_floor == FLOOR_COUNT - 1) {
        elevator->direction = -1;
      } else {
        elevator->current_floor++;
      }
    } else {
      if (elevator->current_floor == 0) {
        elevator->direction = 1;
      } else {
        elevator->current_floor--;
      }
    }
    for (int i = 0; i < REQUEST_COUNT; i++) {
      if (requests[i].floor == elevator->current_floor && requests[i].direction == elevator->direction) {
        pthread_mutex_lock(&requests[i].mutex);
        pthread_cond_signal(&requests[i].cond);
        pthread_mutex_unlock(&requests[i].mutex);
      }
    }
    sleep(1);
  }
  return NULL;
}

int main() {
  srand(time(NULL));
  init_requests();
  init_elevators();
  pthread_t request_threads[REQUEST_COUNT];
  pthread_t elevator_threads[ELEVATOR_COUNT];
  for (int i = 0; i < REQUEST_COUNT; i++) {
    pthread_create(&request_threads[i], NULL, request_thread, &requests[i]);
  }
  for (int i = 0; i < ELEVATOR_COUNT; i++) {
    pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
  }
  for (int i = 0; i < REQUEST_COUNT; i++) {
    pthread_join(request_threads[i], NULL);
  }
  for (int i = 0; i < ELEVATOR_COUNT; i++) {
    pthread_join(elevator_threads[i], NULL);
  }
  return 0;
}