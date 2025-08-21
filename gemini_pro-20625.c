//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_CUSTOMERS 10
#define NUM_ITEMS 100

// Define the semaphore variables
sem_t mutex;
sem_t empty;
sem_t full;

// Define the shared variables
int buffer[NUM_ITEMS];
int in = 0;
int out = 0;

// Define the customer thread function
void *customer(void *arg) {
  int item;

  while (1) {
    // Wait for the buffer to be full
    sem_wait(&full);

    // Lock the mutex
    sem_wait(&mutex);

    // Remove an item from the buffer
    item = buffer[out];
    out = (out + 1) % NUM_ITEMS;

    // Unlock the mutex
    sem_post(&mutex);

    // Signal that the buffer is not full
    sem_post(&empty);

    // Use the item
    printf("Customer %d used item %d\n", (int)arg, item);

    // Sleep for a random amount of time
    usleep(rand() % 1000000);
  }

  return NULL;
}

// Define the producer thread function
void *producer(void *arg) {
  int item;

  while (1) {
    // Wait for the buffer to be empty
    sem_wait(&empty);

    // Lock the mutex
    sem_wait(&mutex);

    // Add an item to the buffer
    item = rand() % 100;
    buffer[in] = item;
    in = (in + 1) % NUM_ITEMS;

    // Unlock the mutex
    sem_post(&mutex);

    // Signal that the buffer is full
    sem_post(&full);

    // Sleep for a random amount of time
    usleep(rand() % 1000000);
  }

  return NULL;
}

int main() {
  // Initialize the semaphores
  sem_init(&mutex, 0, 1);
  sem_init(&empty, 0, NUM_ITEMS);
  sem_init(&full, 0, 0);

  // Create the customer threads
  pthread_t customers[NUM_CUSTOMERS];
  for (int i = 0; i < NUM_CUSTOMERS; i++) {
    pthread_create(&customers[i], NULL, customer, (void *)i);
  }

  // Create the producer thread
  pthread_t producer;
  pthread_create(&producer, NULL, producer, NULL);

  // Join the threads
  for (int i = 0; i < NUM_CUSTOMERS; i++) {
    pthread_join(customers[i], NULL);
  }
  pthread_join(producer, NULL);

  // Destroy the semaphores
  sem_destroy(&mutex);
  sem_destroy(&empty);
  sem_destroy(&full);

  return 0;
}