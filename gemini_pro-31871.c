//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// The size of the maze
#define MAZE_SIZE 10

// The number of threads to use
#define NUM_THREADS 4

// The maze
int maze[MAZE_SIZE][MAZE_SIZE];

// The starting and ending points of the maze
int start_x, start_y, end_x, end_y;

// Mutex to protect the maze
pthread_mutex_t maze_mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable to signal when the maze is solved
pthread_cond_t maze_solved_cond = PTHREAD_COND_INITIALIZER;

// Thread function
void *thread_func(void *arg) {
    // Get the thread ID
    int thread_id = (int)arg;

    // Initialize the random number generator
    srand(thread_id);

    // Loop until the maze is solved
    while (1) {
        // Lock the maze
        pthread_mutex_lock(&maze_mutex);

        // Check if the maze is solved
        if (maze[end_x][end_y] == 1) {
            // Unlock the maze
            pthread_mutex_unlock(&maze_mutex);

            // Signal that the maze is solved
            pthread_cond_signal(&maze_solved_cond);

            // Exit the thread
            pthread_exit(NULL);
        }

        // Generate a random position in the maze
        int x = rand() % MAZE_SIZE;
        int y = rand() % MAZE_SIZE;

        // Check if the position is valid
        if (maze[x][y] == 0) {
            // Mark the position as visited
            maze[x][y] = 1;

            // Check if the position is the starting point or the ending point
            if (x == start_x && y == start_y) {
                // Set the starting point
                start_x = x;
                start_y = y;
            } else if (x == end_x && y == end_y) {
                // Set the ending point
                end_x = x;
                end_y = y;
            }

            // Unlock the maze
            pthread_mutex_unlock(&maze_mutex);
        }
    }

    return NULL;
}

int main() {
    // Initialize the maze
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            maze[i][j] = 0;
        }
    }

    // Set the starting and ending points of the maze
    start_x = 0;
    start_y = 0;
    end_x = MAZE_SIZE - 1;
    end_y = MAZE_SIZE - 1;

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)i);
    }

    // Wait for the maze to be solved
    pthread_cond_wait(&maze_solved_cond, &maze_mutex);

    // Print the maze
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }

    // Destroy the mutex and condition variable
    pthread_mutex_destroy(&maze_mutex);
    pthread_cond_destroy(&maze_solved_cond);

    return 0;
}