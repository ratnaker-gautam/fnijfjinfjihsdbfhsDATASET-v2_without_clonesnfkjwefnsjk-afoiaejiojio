//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

// Constants
#define WIDTH 100
#define HEIGHT 100
#define NUM_THREADS 4

// Global variables
int maze[WIDTH][HEIGHT];
int visited[WIDTH][HEIGHT];
pthread_mutex_t mutex;

// Function to generate a random number between 0 and 3
int random_direction() {
  return rand() % 4;
}

// Function to check if a given cell is valid
int is_valid(int x, int y) {
  return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && !visited[x][y];
}

// Function to generate the maze
void *generate_maze(void *arg) {
  int i, j, x, y, direction;
  int *thread_id = (int *)arg;

  // Initialize the maze and visited arrays
  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      maze[i][j] = 1;
      visited[i][j] = 0;
    }
  }

  // Pick a starting cell
  x = rand() % WIDTH;
  y = rand() % HEIGHT;

  // Mark the starting cell as visited
  visited[x][y] = 1;

  // Generate the maze using a depth-first search algorithm
  while (1) {
    // Get a random direction
    direction = random_direction();

    // Check if the selected direction is valid
    switch (direction) {
    case 0: // Up
      if (is_valid(x, y - 1)) {
        maze[x][y] &= ~0x08;  // Clear the north wall
        maze[x][y - 1] &= ~0x02;  // Clear the south wall
        y--;
      }
      break;
    case 1: // Right
      if (is_valid(x + 1, y)) {
        maze[x][y] &= ~0x01;  // Clear the east wall
        maze[x + 1][y] &= ~0x08;  // Clear the west wall
        x++;
      }
      break;
    case 2: // Down
      if (is_valid(x, y + 1)) {
        maze[x][y] &= ~0x02;  // Clear the south wall
        maze[x][y + 1] &= ~0x08;  // Clear the north wall
        y++;
      }
      break;
    case 3: // Left
      if (is_valid(x - 1, y)) {
        maze[x][y] &= ~0x08;  // Clear the west wall
        maze[x - 1][y] &= ~0x01;  // Clear the east wall
        x--;
      }
      break;
    }

    // Check if we have visited all cells
    int all_visited = 1;
    for (i = 0; i < WIDTH; i++) {
      for (j = 0; j < HEIGHT; j++) {
        if (!visited[i][j]) {
          all_visited = 0;
          break;
        }
      }
    }

    // If all cells have been visited, break out of the loop
    if (all_visited) {
      break;
    }

    pthread_mutex_lock(&mutex);
    printf("Thread %d: Visited cell (%d, %d)\n", *thread_id, x, y);
    pthread_mutex_unlock(&mutex);

  }

  // Return NULL to indicate that the thread has finished execution
  return NULL;
}

// Main function
int main() {
  int i, j;

  // Initialize the mutex
  pthread_mutex_init(&mutex, NULL);

  // Create the threads
  pthread_t threads[NUM_THREADS];
  int thread_ids[NUM_THREADS];
  for (i = 0; i < NUM_THREADS; i++) {
    thread_ids[i] = i;
    pthread_create(&threads[i], NULL, generate_maze, &thread_ids[i]);
  }

  // Join the threads
  for (i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the mutex
  pthread_mutex_destroy(&mutex);

  // Print the maze
  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }

  return 0;
}