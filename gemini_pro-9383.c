//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_FLOORS 5
#define NUM_ELEVATORS 2

typedef struct {
  int floor;
  int direction;
  pthread_mutex_t mutex;
  pthread_cond_t cond;
} elevator_t;

typedef struct {
  int floor;
  int direction;
  pthread_mutex_t mutex;
  pthread_cond_t cond;
} passenger_t;

elevator_t elevators[NUM_ELEVATORS];
passenger_t passengers[NUM_FLOORS];

sem_t elevator_sem;
sem_t passenger_sem;

void *elevator_thread(void *arg) {
  int elevator_id = (int)arg;
  elevator_t *elevator = &elevators[elevator_id];

  while (1) {
    sem_wait(&elevator_sem);
    pthread_mutex_lock(&elevator->mutex);

    while (elevator->floor == -1) {
      pthread_cond_wait(&elevator->cond, &elevator->mutex);
    }

    if (elevator->direction == 1) {
      for (int i = elevator->floor; i < NUM_FLOORS; i++) {
        if (passengers[i].direction == 1) {
          elevator->floor = i;
          pthread_mutex_unlock(&elevator->mutex);
          sem_post(&passenger_sem);
          pthread_mutex_lock(&elevator->mutex);
        }
      }
    } else {
      for (int i = elevator->floor; i >= 0; i--) {
        if (passengers[i].direction == -1) {
          elevator->floor = i;
          pthread_mutex_unlock(&elevator->mutex);
          sem_post(&passenger_sem);
          pthread_mutex_lock(&elevator->mutex);
        }
      }
    }

    elevator->floor = -1;
    pthread_cond_signal(&elevator->cond);
    pthread_mutex_unlock(&elevator->mutex);
  }

  return NULL;
}

void *passenger_thread(void *arg) {
  int passenger_id = (int)arg;
  passenger_t *passenger = &passengers[passenger_id];

  while (1) {
    sem_wait(&passenger_sem);
    pthread_mutex_lock(&passenger->mutex);

    while (passenger->floor == -1) {
      pthread_cond_wait(&passenger->cond, &passenger->mutex);
    }

    int elevator_id = -1;
    for (int i = 0; i < NUM_ELEVATORS; i++) {
      elevator_t *elevator = &elevators[i];
      if (elevator->floor == passenger->floor && elevator->direction == passenger->direction) {
        elevator_id = i;
        break;
      }
    }

    if (elevator_id != -1) {
      elevator_t *elevator = &elevators[elevator_id];
      pthread_mutex_unlock(&passenger->mutex);
      sem_post(&elevator_sem);
      pthread_mutex_lock(&elevator->mutex);
      elevator->floor = passenger->floor;
      pthread_cond_signal(&elevator->cond);
      pthread_mutex_unlock(&elevator->mutex);
    } else {
      pthread_mutex_unlock(&passenger->mutex);
    }
  }

  return NULL;
}

int main() {
  sem_init(&elevator_sem, 0, NUM_ELEVATORS);
  sem_init(&passenger_sem, 0, 0);

  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].floor = -1;
    elevators[i].direction = 1;
    pthread_mutex_init(&elevators[i].mutex, NULL);
    pthread_cond_init(&elevators[i].cond, NULL);
  }

  for (int i = 0; i < NUM_FLOORS; i++) {
    passengers[i].floor = i;
    passengers[i].direction = 1;
    pthread_mutex_init(&passengers[i].mutex, NULL);
    pthread_cond_init(&passengers[i].cond, NULL);
  }

  pthread_t elevator_threads[NUM_ELEVATORS];
  pthread_t passenger_threads[NUM_FLOORS];

  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_create(&elevator_threads[i], NULL, elevator_thread, (void *)i);
  }

  for (int i = 0; i < NUM_FLOORS; i++) {
    pthread_create(&passenger_threads[i], NULL, passenger_thread, (void *)i);
  }

  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_join(elevator_threads[i], NULL);
  }

  for (int i = 0; i < NUM_FLOORS; i++) {
    pthread_join(passenger_threads[i], NULL);
  }

  return 0;
}