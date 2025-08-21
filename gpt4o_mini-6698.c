//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAZE_SIZE 6

// Directions for moving in the maze (right, down, left, up)
int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

int maze[MAZE_SIZE][MAZE_SIZE] = {
    {1, 0, 0, 0, 0, 0},
    {1, 1, 1, 0, 1, 0},
    {0, 0, 1, 0, 1, 0},
    {0, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 1},
    {0, 1, 1, 0, 0, 1}
};

int visited[MAZE_SIZE][MAZE_SIZE] = {0};
int found = 0;

typedef struct {
    int x, y;
} Position;

void* search_path(void* arg) {
    Position pos = *((Position*)arg);
    free(arg);

    if (found || visited[pos.x][pos.y] || maze[pos.x][pos.y] == 0) {
        pthread_exit(NULL);
    }

    if (pos.x == MAZE_SIZE - 1 && pos.y == MAZE_SIZE - 1) {
        found = 1;
        printf("Path found to (%d, %d)\n", pos.x, pos.y);
        pthread_exit(NULL);
    }

    visited[pos.x][pos.y] = 1;

    for (int i = 0; i < 4; i++) {
        Position* newPos = malloc(sizeof(Position));
        newPos->x = pos.x + directions[i][0];
        newPos->y = pos.y + directions[i][1];

        if (newPos->x >= 0 && newPos->x < MAZE_SIZE && newPos->y >= 0 && newPos->y < MAZE_SIZE) {
            pthread_t thread;
            pthread_create(&thread, NULL, search_path, newPos);
            pthread_detach(thread);
        } else {
            free(newPos);
        }
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t thread;
    Position* start = malloc(sizeof(Position));
    start->x = 0;
    start->y = 0;

    pthread_create(&thread, NULL, search_path, start);
    pthread_detach(thread);

    // Wait for a while to let the threads finish
    for (int i = 0; i < 100; i++) {
        if (found) {
            break;
        }
        struct timespec ts = {0, 10000000}; // Sleep for 10ms
        nanosleep(&ts, NULL);
    }

    if (!found) {
        printf("No path found to the destination.\n");
    }

    return 0;
}