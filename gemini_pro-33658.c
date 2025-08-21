//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_BAGS 100
#define NUM_CONVEYORS 10
#define NUM_TERMINALS 5

typedef struct {
  int id;
  int weight;
  int destination;
} baggage;

typedef struct {
  int id;
  int capacity;
} conveyor;

typedef struct {
  int id;
  int num_bags;
  baggage *bags[NUM_BAGS];
} terminal;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
sem_t conveyors[NUM_CONVEYORS];

void *baggage_handler(void *arg) {
  baggage *bag = (baggage *)arg;

  while (1) {
    // Acquire a lock on the mutex
    pthread_mutex_lock(&mutex);

    // Find a conveyor with available capacity
    for (int i = 0; i < NUM_CONVEYORS; i++) {
      if (sem_trywait(&conveyors[i]) == 0) {
        // Conveyor found, release the mutex and load the bag onto the conveyor
        pthread_mutex_unlock(&mutex);
        sem_post(&conveyors[i]);

        printf("Bag %d loaded onto conveyor %d\n", bag->id, i);
        break;
      }
    }

    // No conveyor with available capacity found, release the mutex and wait for a conveyor to become available
    pthread_mutex_unlock(&mutex);
    sem_wait(&conveyors[0]);
  }

  return NULL;
}

int main() {
  srand(time(NULL));

  // Initialize the conveyors
  for (int i = 0; i < NUM_CONVEYORS; i++) {
    sem_init(&conveyors[i], 0, 10);
  }

  // Create the baggage handlers
  pthread_t baggage_handlers[NUM_BAGS];
  for (int i = 0; i < NUM_BAGS; i++) {
    baggage *bag = malloc(sizeof(baggage));
    bag->id = i;
    bag->weight = rand() % 100;
    bag->destination = rand() % NUM_TERMINALS;

    pthread_create(&baggage_handlers[i], NULL, baggage_handler, bag);
  }

  // Wait for the baggage handlers to finish
  for (int i = 0; i < NUM_BAGS; i++) {
    pthread_join(baggage_handlers[i], NULL);
  }

  // Destroy the conveyors
  for (int i = 0; i < NUM_CONVEYORS; i++) {
    sem_destroy(&conveyors[i]);
  }

  return 0;
}