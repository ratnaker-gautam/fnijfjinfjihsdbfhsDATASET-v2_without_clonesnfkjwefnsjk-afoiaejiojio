//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: asynchronous
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25

int grid[HEIGHT][WIDTH];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *run(void *arg) {
  while (true) {
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        int count = 0;
        for (int dy = -1; dy <= 1; dy++) {
          for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue;
            if (x + dx < 0 || x + dx >= WIDTH || y + dy < 0 || y + dy >= HEIGHT) continue;
            count += grid[y + dy][x + dx];
          }
        }
        pthread_mutex_lock(&mutex);
        if (count == 3 || (count == 2 && grid[y][x])) {
          grid[y][x] = 1;
        } else {
          grid[y][x] = 0;
        }
        pthread_mutex_unlock(&mutex);
      }
    }
    usleep(100000);
  }
  return NULL;
}

int main() {
  pthread_t thread;
  pthread_create(&thread, NULL, run, NULL);
  while (true) {
    pthread_mutex_lock(&mutex);
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        printf("%c", grid[y][x] ? '#' : ' ');
      }
      printf("\n");
    }
    pthread_mutex_unlock(&mutex);
    usleep(100000);
  }
  return 0;
}