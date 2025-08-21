//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_INTERSECTIONS 4
#define NUM_CARS 100

// Semaphore to protect the shared memory
sem_t mutex;

// Shared memory to store the number of cars at each intersection
int intersection_cars[NUM_INTERSECTIONS];

// Thread function for each car
void *car(void *arg) {
  int car_id = *(int *)arg;

  // Drive around the city forever
  while (1) {
    // Get a random intersection to drive to
    int intersection_id = rand() % NUM_INTERSECTIONS;

    // Wait for the semaphore to enter the critical section
    sem_wait(&mutex);

    // Increment the number of cars at the intersection
    intersection_cars[intersection_id]++;

    // Signal the semaphore to leave the critical section
    sem_post(&mutex);

    // Drive to the intersection
    printf("Car %d driving to intersection %d\n", car_id, intersection_id);

    // Sleep for a random amount of time to simulate driving
    sleep(rand() % 5);

    // Wait for the semaphore to enter the critical section
    sem_wait(&mutex);

    // Decrement the number of cars at the intersection
    intersection_cars[intersection_id]--;

    // Signal the semaphore to leave the critical section
    sem_post(&mutex);

    // Drive away from the intersection
    printf("Car %d driving away from intersection %d\n", car_id, intersection_id);
  }

  return NULL;
}

int main() {
  // Initialize the semaphores
  sem_init(&mutex, 0, 1);

  // Create the threads for each car
  pthread_t cars[NUM_CARS];
  for (int i = 0; i < NUM_CARS; i++) {
    pthread_create(&cars[i], NULL, car, &i);
  }

  // Join the threads
  for (int i = 0; i < NUM_CARS; i++) {
    pthread_join(cars[i], NULL);
  }

  // Destroy the semaphores
  sem_destroy(&mutex);

  return 0;
}