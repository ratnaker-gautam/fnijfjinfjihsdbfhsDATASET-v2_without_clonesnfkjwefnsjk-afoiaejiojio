//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20
#define WALL '#'
#define PATH ' '
#define START 'S'
#define END 'E'

char maze[HEIGHT][WIDTH];
pthread_mutex_t mutex;

void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                maze[i][j] = WALL;
            } else {
                maze[i][j] = (rand() % 100 < 70) ? PATH : WALL; // 70% chance to be a path
            }
        }
    }
    maze[1][1] = START; // Starting point
    maze[HEIGHT - 2][WIDTH - 2] = END; // Ending point
}

void printMaze() {
    pthread_mutex_lock(&mutex);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
    pthread_mutex_unlock(&mutex);
}

void *generateMaze(void *arg) {
    srand(time(NULL) ^ pthread_self()); // Seed random for each thread
    for (int i = 0; i < 1000; i++) {
        int x = rand() % (HEIGHT - 2) + 1;
        int y = rand() % (WIDTH - 2) + 1;
        if (maze[x][y] == PATH) {
            maze[x][y] = WALL; // Randomly turn path into a wall
        } else {
            maze[x][y] = PATH; // Turn wall into a path
        }
        printMaze();
        usleep(100000); // Sleep for 0.1 seconds
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    pthread_t threads[2];
    pthread_mutex_init(&mutex, NULL);
    initializeMaze();

    printf("Initial Maze:\n");
    printMaze();

    // Creating multiple threads to modify the maze
    for (int i = 0; i < 2; i++) {
        pthread_create(&threads[i], NULL, generateMaze, NULL);
    }

    // Join threads back to the main thread
    for (int i = 0; i < 2; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Final Maze:\n");
    printMaze();

    pthread_mutex_destroy(&mutex);
    return 0;
}