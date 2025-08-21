//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_FLOORS 5
#define NUM_ELEVATORS 2
#define NUM_PEOPLE 10

typedef struct Floor {
  int num_people;
  pthread_cond_t cond;
  pthread_mutex_t mutex;
} Floor;

typedef struct Elevator {
  int floor;
  int direction;
  pthread_cond_t cond;
  pthread_mutex_t mutex;
} Elevator;

Floor floors[NUM_FLOORS];
Elevator elevators[NUM_ELEVATORS];

void init_floors() {
  for (int i = 0; i < NUM_FLOORS; i++) {
    floors[i].num_people = 0;
    pthread_cond_init(&floors[i].cond, NULL);
    pthread_mutex_init(&floors[i].mutex, NULL);
  }
}

void init_elevators() {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].floor = 0;
    elevators[i].direction = 1;
    pthread_cond_init(&elevators[i].cond, NULL);
    pthread_mutex_init(&elevators[i].mutex, NULL);
  }
}

void *elevator_thread(void *arg) {
  Elevator *elevator = (Elevator *)arg;

  while (1) {
    pthread_mutex_lock(&elevator->mutex);
    while (floors[elevator->floor].num_people == 0) {
      pthread_cond_wait(&elevator->cond, &elevator->mutex);
    }
    pthread_mutex_unlock(&elevator->mutex);

    pthread_mutex_lock(&floors[elevator->floor].mutex);
    floors[elevator->floor].num_people--;
    pthread_mutex_unlock(&floors[elevator->floor].mutex);

    pthread_mutex_lock(&elevator->mutex);
    elevator->floor += elevator->direction;
    if (elevator->floor == 0 || elevator->floor == NUM_FLOORS - 1) {
      elevator->direction *= -1;
    }
    pthread_mutex_unlock(&elevator->mutex);

    pthread_mutex_lock(&floors[elevator->floor].mutex);
    floors[elevator->floor].num_people++;
    pthread_cond_signal(&floors[elevator->floor].cond);
    pthread_mutex_unlock(&floors[elevator->floor].mutex);
  }

  return NULL;
}

void *person_thread(void *arg) {
  int floor = rand() % NUM_FLOORS;
  int destination = rand() % NUM_FLOORS;

  while (floor == destination) {
    destination = rand() % NUM_FLOORS;
  }

  pthread_mutex_lock(&floors[floor].mutex);
  floors[floor].num_people++;
  pthread_cond_signal(&floors[floor].cond);
  pthread_mutex_unlock(&floors[floor].mutex);

  pthread_mutex_lock(&elevators[0].mutex);
  while (elevators[0].floor != floor && elevators[0].direction != (floor > elevators[0].floor ? 1 : -1)) {
    pthread_cond_wait(&elevators[0].cond, &elevators[0].mutex);
  }
  pthread_mutex_unlock(&elevators[0].mutex);

  pthread_mutex_lock(&elevators[0].mutex);
  elevators[0].direction = (destination > floor ? 1 : -1);
  pthread_cond_signal(&elevators[0].cond);
  pthread_mutex_unlock(&elevators[0].mutex);

  pthread_mutex_lock(&floors[destination].mutex);
  while (floors[destination].num_people == 0) {
    pthread_cond_wait(&floors[destination].cond, &floors[destination].mutex);
  }
  pthread_mutex_unlock(&floors[destination].mutex);

  pthread_mutex_lock(&floors[destination].mutex);
  floors[destination].num_people--;
  pthread_mutex_unlock(&floors[destination].mutex);

  return NULL;
}

int main() {
  init_floors();
  init_elevators();

  pthread_t elevator_threads[NUM_ELEVATORS];
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
  }

  pthread_t person_threads[NUM_PEOPLE];
  for (int i = 0; i < NUM_PEOPLE; i++) {
    pthread_create(&person_threads[i], NULL, person_thread, NULL);
  }

  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_join(elevator_threads[i], NULL);
  }

  for (int i = 0; i < NUM_PEOPLE; i++) {
    pthread_join(person_threads[i], NULL);
  }

  return 0;
}