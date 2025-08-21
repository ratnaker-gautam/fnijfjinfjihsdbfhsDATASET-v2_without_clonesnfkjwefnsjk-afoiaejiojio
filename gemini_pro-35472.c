//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: lively
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

// Thread function to navigate the maze
void* thread_maze(void* arg) {
    int* path = (int*)arg;

    // Wander through the maze, avoiding dead ends and pitfalls
    printf("Thread %d: Embarking on the perilous path!\n", *path);
    while (*path != 0) {
        int choice = rand() % 3; // Choose a random direction

        switch (choice) {
            case 0: // North
                if (*path < 5) {
                    *path += 5;
                }
                break;
            case 1: // East
                if (*path % 5 != 4) {
                    *path += 1;
                }
                break;
            case 2: // South
                if (*path > 5) {
                    *path -= 5;
                }
                break;
            case 3: // West
                if (*path % 5 != 0) {
                    *path -= 1;
                }
                break;
        }

        // Celebrate each successful move
        printf("Thread %d: Moved to position %d!\n", *path);
    }

    // Triumphant return from the maze
    printf("Thread %d: Found the exit! Escaping the labyrinth...\n", *path);
    return NULL;
}

int main() {
    // Create a labyrinth of threads
    int num_threads = 5;
    pthread_t threads[num_threads];

    // Randomly generate starting positions for each thread
    int starting_positions[num_threads];
    for (int i = 0; i < num_threads; i++) {
        starting_positions[i] = rand() % 25;
    }

    // Dispatch the threads into the maze
    printf("Unleashing %d valiant threads into the maze...\n", num_threads);
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_maze, &starting_positions[i]);
    }

    // Join the threads, awaiting their triumphant return
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // The labyrinth is conquered, the threads have escaped!
    printf("Congratulations! All threads have traversed the maze successfully!\n");
    return 0;
}