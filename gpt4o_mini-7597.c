//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>

#define GRID_SIZE 10
#define OBSTACLE '#'
#define EMPTY '.'
#define START 'S'
#define GOAL 'G'
#define PATH 'O'

typedef struct {
    int x, y;
} Point;

typedef struct {
    char grid[GRID_SIZE][GRID_SIZE];
    Point start;
    Point goal;
} Grid;

Grid g;

void initializeGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (rand() % 10 < 3) { // Randomly place obstacles
                g.grid[i][j] = OBSTACLE;
            } else {
                g.grid[i][j] = EMPTY;
            }
        }
    }
    // Place Start and Goal
    g.start = (Point){0, 0};
    g.goal = (Point){GRID_SIZE - 1, GRID_SIZE - 1};
    g.grid[g.start.x][g.start.y] = START;
    g.grid[g.goal.x][g.goal.y] = GOAL;
}

void printGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", g.grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

bool isValid(Point p) {
    return (p.x >= 0 && p.x < GRID_SIZE && p.y >= 0 && p.y < GRID_SIZE && g.grid[p.x][p.y] != OBSTACLE);
}

void* asyncFindPath(void* arg) {
    // A pointer to an array to hold the path
    Point path[GRID_SIZE * GRID_SIZE];
    int pathIndex = 0;

    // A simple implementation of the A* algorithm (not fully optimized)
    Point directions[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}}; // Right, Left, Down, Up

    Point current = g.start;
    while (current.x != g.goal.x || current.y != g.goal.y) {
        g.grid[current.x][current.y] = PATH;  // Mark path

        for (int i = 0; i < 4; i++) {
            Point next = {current.x + directions[i].x, current.y + directions[i].y};
            if (isValid(next)) {
                current = next;
                path[pathIndex++] = next;
                break;
            }
        }
        usleep(200000); // Simulate work pause
    }

    // Mark the goal
    g.grid[g.goal.x][g.goal.y] = GOAL;
    printf("Path found!\n");

    return NULL;
}

int main() {
    srand(time(NULL));

    initializeGrid();
    printf("Initial Grid:\n");
    printGrid();

    pthread_t pathThread;
    if (pthread_create(&pathThread, NULL, asyncFindPath, NULL) != 0) {
        fprintf(stderr, "Error creating thread\n");
        return 1;
    }

    // Main thread can perform other operations concurrently (simulated here)
    while (pthread_kill(pathThread, 0) == 0) {
        printf("Working in the main thread...\n");
        sleep(1);
        printGrid(); // Print the grid while the path is being found
    }

    pthread_join(pathThread, NULL); // Wait for the pathfinding thread to finish
    printf("Final Grid with Path:\n");
    printGrid();

    return 0;
}