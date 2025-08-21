//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

char maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    { '#', '#', '#', '#', '#', '#', '#', '#', '#', '#' },
    { '#', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', '#' },
    { '#', ' ', '#', ' ', '#', ' ', '#', '#', ' ', '#' },
    { '#', ' ', '#', ' ', ' ', ' ', ' ', '#', ' ', '#' },
    { '#', ' ', '#', ' ', '#', '#', '#', '#', ' ', '#' },
    { '#', ' ', ' ', ' ', ' ', ' ', '#', ' ', ' ', '#' },
    { '#', '#', '#', '#', '#', ' ', '#', '#', '#', '#' },
    { '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', 'E', '#' },
    { '#', '#', '#', '#', '#', '#', '#', '#', '#', '#' },
    { '#', '#', '#', '#', '#', '#', '#', '#', '#', '#' }
};

typedef struct {
    int x;
    int y;
} Position;

Position start = {1, 1}; // Starting position
int found = 0; // Flag indicating if exit is found
pthread_mutex_t lock;

void print_maze() {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            if (i == start.y && j == start.x) 
                printf("S "); // Start 'S'
            else if (maze[i][j] == 'E') 
                printf("E "); // Exit 'E'
            else 
                printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void *find_exit(void *arg) {
    Position pos = *((Position *)arg);
    // Simple backtracking algorithm to find exit
    if (pos.x < 0 || pos.x >= MAZE_WIDTH || pos.y < 0 || pos.y >= MAZE_HEIGHT || 
        maze[pos.y][pos.x] == '#' || maze[pos.y][pos.x] == 'v') {
        return NULL;
    }
    if (maze[pos.y][pos.x] == 'E') {
        pthread_mutex_lock(&lock);
        found = 1;
        pthread_mutex_unlock(&lock);
        return NULL;
    }

    // Mark the position as visited
    maze[pos.y][pos.x] = 'v';

    print_maze(); // Print current state of the maze

    // Create threads to explore neighboring cells
    Position moves[4] = {{pos.x+1, pos.y}, {pos.x-1, pos.y}, {pos.x, pos.y+1}, {pos.x, pos.y-1}};
    pthread_t threads[4];

    for (int i = 0; i < 4; i++) {
        if (!found) {
            pthread_create(&threads[i], NULL, find_exit, (void *)&moves[i]);
        }
    }

    for (int i = 0; i < 4; i++) {
        if (!found) {
            pthread_join(threads[i], NULL);
        }
    }

    // Unmark the position for further exploration
    maze[pos.y][pos.x] = ' ';

    return NULL;
}

int main() {
    pthread_mutex_init(&lock, NULL);

    printf("Maze:\n");
    print_maze();

    Position start_pos = start;
    find_exit((void *)&start_pos);

    pthread_mutex_destroy(&lock);

    if (found) {
        printf("Exit found!\n");
    } else {
        printf("No exit found.\n");
    }

    return 0;
}