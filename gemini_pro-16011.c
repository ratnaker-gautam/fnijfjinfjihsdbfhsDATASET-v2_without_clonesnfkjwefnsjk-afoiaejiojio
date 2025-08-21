//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Baggage item struct
typedef struct {
  int id;
  char *destination;
  int weight;
} baggage_item;

// Baggage belt struct
typedef struct {
  pthread_mutex_t lock;
  pthread_cond_t cond;
  baggage_item *items;
  int capacity;
  int size;
} baggage_belt;

// Create a new baggage belt
baggage_belt *baggage_belt_create(int capacity) {
  baggage_belt *belt = (baggage_belt *)malloc(sizeof(baggage_belt));
  if (!belt) {
    return NULL;
  }

  belt->capacity = capacity;
  belt->size = 0;
  belt->items = (baggage_item *)malloc(sizeof(baggage_item) * capacity);
  if (!belt->items) {
    free(belt);
    return NULL;
  }

  pthread_mutex_init(&belt->lock, NULL);
  pthread_cond_init(&belt->cond, NULL);

  return belt;
}

// Destroy a baggage belt
void baggage_belt_destroy(baggage_belt *belt) {
  pthread_mutex_destroy(&belt->lock);
  pthread_cond_destroy(&belt->cond);
  free(belt->items);
  free(belt);
}

// Add a baggage item to the belt
void baggage_belt_add(baggage_belt *belt, baggage_item *item) {
  pthread_mutex_lock(&belt->lock);
  while (belt->size == belt->capacity) {
    pthread_cond_wait(&belt->cond, &belt->lock);
  }

  belt->items[belt->size++] = *item;
  pthread_cond_signal(&belt->cond);
  pthread_mutex_unlock(&belt->lock);
}

// Remove a baggage item from the belt
baggage_item *baggage_belt_remove(baggage_belt *belt) {
  pthread_mutex_lock(&belt->lock);
  while (belt->size == 0) {
    pthread_cond_wait(&belt->cond, &belt->lock);
  }

  baggage_item *item = &belt->items[belt->size - 1];
  belt->size--;
  pthread_cond_signal(&belt->cond);
  pthread_mutex_unlock(&belt->lock);

  return item;
}

// Baggage handler thread function
void *baggage_handler(void *arg) {
  baggage_belt *belt = (baggage_belt *)arg;

  while (1) {
    // Get a baggage item from the belt
    baggage_item *item = baggage_belt_remove(belt);

    // Process the baggage item
    printf("Processing baggage item %d to %s (weight: %d kg)\n", item->id, item->destination, item->weight);

    // Sleep for a random amount of time to simulate processing
    usleep(rand() % 1000000);
  }

  return NULL;
}

// Main function
int main() {
  // Create the baggage belt
  baggage_belt *belt = baggage_belt_create(10);
  if (!belt) {
    fprintf(stderr, "Error creating baggage belt\n");
    return 1;
  }

  // Create baggage items
  baggage_item items[] = {
      {1, "London", 20},
      {2, "Paris", 15},
      {3, "Rome", 25},
      {4, "Madrid", 18},
      {5, "Berlin", 22},
  };

  // Add baggage items to the belt
  for (int i = 0; i < sizeof(items) / sizeof(baggage_item); i++) {
    baggage_belt_add(belt, &items[i]);
  }

  // Create baggage handler threads
  pthread_t handlers[5];
  for (int i = 0; i < 5; i++) {
    if (pthread_create(&handlers[i], NULL, baggage_handler, belt) != 0) {
      fprintf(stderr, "Error creating baggage handler thread\n");
      return 1;
    }
  }

  // Wait for baggage handler threads to finish
  for (int i = 0; i < 5; i++) {
    pthread_join(handlers[i], NULL);
  }

  // Destroy the baggage belt
  baggage_belt_destroy(belt);

  return 0;
}