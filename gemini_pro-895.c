//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of candidates and voters
#define NUM_CANDIDATES 5
#define NUM_VOTERS 100

// Define the candidate names
char *candidates[] = {"Alice", "Bob", "Carol", "Dave", "Eve"};

// Define the voter votes
int votes[NUM_CANDIDATES];

// Define the mutex lock
pthread_mutex_t lock;

// Define the thread function
void *vote(void *arg) {
  int voter_id = *(int *)arg;

  // Acquire the lock
  pthread_mutex_lock(&lock);

  // Cast a vote for a random candidate
  int candidate_id = rand() % NUM_CANDIDATES;
  votes[candidate_id]++;

  // Release the lock
  pthread_mutex_unlock(&lock);

  return NULL;
}

int main() {
  // Initialize the votes
  for (int i = 0; i < NUM_CANDIDATES; i++) {
    votes[i] = 0;
  }

  // Initialize the mutex lock
  pthread_mutex_init(&lock, NULL);

  // Create the threads
  pthread_t threads[NUM_VOTERS];
  for (int i = 0; i < NUM_VOTERS; i++) {
    pthread_create(&threads[i], NULL, vote, &i);
  }

  // Join the threads
  for (int i = 0; i < NUM_VOTERS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the results
  printf("Election results:\n");
  for (int i = 0; i < NUM_CANDIDATES; i++) {
    printf("%s: %d votes\n", candidates[i], votes[i]);
  }

  // Destroy the mutex lock
  pthread_mutex_destroy(&lock);

  return 0;
}