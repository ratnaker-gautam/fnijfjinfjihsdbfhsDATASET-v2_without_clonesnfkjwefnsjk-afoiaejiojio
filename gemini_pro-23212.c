//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define WIDTH 80
#define HEIGHT 25

// Game board
char board[HEIGHT][WIDTH];

// Semaphore to protect the board
sem_t board_sem;

// Thread function
void *thread_func(void *arg) {
  int x, y;
  while (1) {
    // Lock the board
    sem_wait(&board_sem);

    // Get a random position
    x = rand() % WIDTH;
    y = rand() % HEIGHT;

    // Toggle the cell at the position
    board[y][x] = !board[y][x];

    // Unlock the board
    sem_post(&board_sem);
  }
}

int main() {
  // Initialize the board
  memset(board, 0, sizeof(board));

  // Initialize the semaphore
  sem_init(&board_sem, 0, 1);

  // Create threads
  pthread_t threads[10];
  for (int i = 0; i < 10; i++) {
    pthread_create(&threads[i], NULL, thread_func, NULL);
  }

  // Main loop
  while (1) {
    // Lock the board
    sem_wait(&board_sem);

    // Print the board
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        printf("%c", board[y][x] ? '*' : ' ');
      }
      printf("\n");
    }

    // Unlock the board
    sem_post(&board_sem);

    // Sleep for a while
    sleep(1);
  }

  // Join threads
  for (int i = 0; i < 10; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the semaphore
  sem_destroy(&board_sem);

  return 0;
}