//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define WIDTH 80
#define HEIGHT 25

int grid[HEIGHT][WIDTH];
int nextgrid[HEIGHT][WIDTH];

int num_threads;
int thread_id;
int num_tasks;
int task_id;

pthread_barrier_t barrier;

void *thread_func(void *arg) {
  int i, j, k, l;
  int count;

  while (1) {
    // Wait for all threads to reach this point
    pthread_barrier_wait(&barrier);

    // Calculate the next generation of the grid
    for (i = task_id; i < HEIGHT; i += num_threads) {
      for (j = 0; j < WIDTH; j++) {
        count = 0;
        for (k = i - 1; k <= i + 1; k++) {
          for (l = j - 1; l <= j + 1; l++) {
            if (k >= 0 && k < HEIGHT && l >= 0 && l < WIDTH && (k != i || l != j)) {
              count += grid[k][l];
            }
          }
        }
        nextgrid[i][j] = (count == 3 || (count == 2 && grid[i][j]));
      }
    }

    // Wait for all threads to finish calculating the next generation
    pthread_barrier_wait(&barrier);

    // Copy the next generation into the current generation
    if (thread_id == 0) {
      memcpy(grid, nextgrid, sizeof(grid));
    }

    // Wait for all threads to reach this point
    pthread_barrier_wait(&barrier);
  }

  return NULL;
}

int main(int argc, char **argv) {
  int i, j;
  pthread_t threads[16];

  // Initialize the grid
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      grid[i][j] = rand() % 2;
    }
  }

  // Get the number of threads to use
  num_threads = atoi(argv[1]);
  if (num_threads <= 0 || num_threads > 16) {
    num_threads = 1;
  }

  // Get the number of tasks to divide the grid into
  num_tasks = HEIGHT / num_threads;
  if (num_tasks <= 0) {
    num_tasks = 1;
  }

  // Initialize the barrier
  pthread_barrier_init(&barrier, NULL, num_threads);

  // Create the threads
  for (i = 0; i < num_threads; i++) {
    thread_id = i;
    task_id = i * num_tasks;
    pthread_create(&threads[i], NULL, thread_func, NULL);
  }

  // Join the threads
  for (i = 0; i < num_threads; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the barrier
  pthread_barrier_destroy(&barrier);

  // Print the final grid
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j] ? '*' : ' ');
    }
    printf("\n");
  }

  return 0;
}