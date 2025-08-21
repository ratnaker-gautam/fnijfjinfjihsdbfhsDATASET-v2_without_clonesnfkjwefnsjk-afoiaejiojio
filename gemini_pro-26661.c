//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_MUTANTS 5

typedef struct {
  int health;
  int damage;
} mutant_t;

pthread_mutex_t health_lock;
mutant_t mutants[NUM_MUTANTS];

void *mutant_thread(void *arg) {
  int id = (int)arg;
  while (1) {
    // Acquire the health lock
    pthread_mutex_lock(&health_lock);

    // Randomly damage another mutant
    int target = rand() % NUM_MUTANTS;
    while (target == id) {
      target = rand() % NUM_MUTANTS;
    }
    mutants[target].health -= mutants[id].damage;

    // Release the health lock
    pthread_mutex_unlock(&health_lock);

    // Check if the mutant is dead
    if (mutants[id].health <= 0) {
      printf("Mutant %d has been eliminated!\n", id);
      pthread_exit(NULL);
    }
  }
}

int main() {
  // Initialize the mutants
  int i;
  for (i = 0; i < NUM_MUTANTS; i++) {
    mutants[i].health = 100;
    mutants[i].damage = 10;
  }

  // Initialize the health lock
  pthread_mutex_init(&health_lock, NULL);

  // Create the mutant threads
  pthread_t threads[NUM_MUTANTS];
  for (i = 0; i < NUM_MUTANTS; i++) {
    pthread_create(&threads[i], NULL, mutant_thread, (void *)i);
  }

  // Join the mutant threads
  for (i = 0; i < NUM_MUTANTS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the health lock
  pthread_mutex_destroy(&health_lock);

  return 0;
}