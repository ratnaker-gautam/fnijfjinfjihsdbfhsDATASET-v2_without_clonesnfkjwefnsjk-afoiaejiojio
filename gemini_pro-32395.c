//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 100

// Shared variables
int bingoNumbers[75];
int bingoCards[NUM_THREADS][5][5];
int bingoWinners[NUM_THREADS];

// Mutex to protect shared variables
pthread_mutex_t mutex;

// Thread function
void *bingoThread(void *arg) {
  int id = (int)arg;
  int i, j, k;

  // Initialize bingo card
  for (i = 0; i < 5; i++) {
    for (j = 0; j < 5; j++) {
      bingoCards[id][i][j] = 0;
    }
  }

  // Generate random bingo numbers
  for (i = 0; i < 75; i++) {
    bingoNumbers[i] = i + 1;
  }

  for (i = 0; i < 75; i++) {
    // Get a random number
    int r = rand() % 75;

    // Swap the numbers
    int temp = bingoNumbers[i];
    bingoNumbers[i] = bingoNumbers[r];
    bingoNumbers[r] = temp;
  }

  // Mark off numbers on bingo card
  for (i = 0; i < 75; i++) {
    for (j = 0; j < 5; j++) {
      for (k = 0; k < 5; k++) {
        if (bingoCards[id][j][k] == bingoNumbers[i]) {
          bingoCards[id][j][k] = -1;
        }
      }
    }

    // Check for bingo
    int bingo = 1;
    for (j = 0; j < 5; j++) {
      if (bingoCards[id][j][0] != -1) {
        bingo = 0;
        break;
      }
      if (bingoCards[id][j][1] != -1) {
        bingo = 0;
        break;
      }
      if (bingoCards[id][j][2] != -1) {
        bingo = 0;
        break;
      }
      if (bingoCards[id][j][3] != -1) {
        bingo = 0;
        break;
      }
      if (bingoCards[id][j][4] != -1) {
        bingo = 0;
        break;
      }
    }

    if (bingo) {
      // Lock the mutex
      pthread_mutex_lock(&mutex);

      // Set the winner flag
      bingoWinners[id] = 1;

      // Unlock the mutex
      pthread_mutex_unlock(&mutex);

      break;
    }
  }

  return NULL;
}

int main() {
  int i, j;

  // Initialize mutex
  pthread_mutex_init(&mutex, NULL);

  // Create threads
  pthread_t threads[NUM_THREADS];
  for (i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, bingoThread, (void *)i);
  }

  // Wait for threads to finish
  for (i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the winning threads
  for (i = 0; i < NUM_THREADS; i++) {
    if (bingoWinners[i]) {
      printf("Thread %d won!\n", i);
    }
  }

  return 0;
}