//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <stdbool.h>

#define ROBOT_COUNT 5
#define GRID_SIZE 10

typedef struct {
    int id;
    int x;
    int y;
    bool active;
} Robot;

Robot robots[ROBOT_COUNT];
pthread_mutex_t lock;

void initializeRobots() {
    for (int i = 0; i < ROBOT_COUNT; i++) {
        robots[i].id = i;
        robots[i].x = rand() % GRID_SIZE;
        robots[i].y = rand() % GRID_SIZE;
        robots[i].active = true;
    }
}

void printGrid() {
    char grid[GRID_SIZE][GRID_SIZE];

    // Initialize grid to empty
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }

    // Place robots on grid
    for (int i = 0; i < ROBOT_COUNT; i++) {
        if (robots[i].active) {
            grid[robots[i].y][robots[i].x] = 'R';
        }
    }

    // Print the grid
    printf("\nCurrent Robot Positions:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void *moveRobot(void *arg) {
    int id = *(int *)arg;
    free(arg); // Free allocated memory for argument

    while (robots[id].active) {
        pthread_mutex_lock(&lock);
        
        // Generate random movement
        int move = rand() % 4;
        int newX = robots[id].x;
        int newY = robots[id].y;

        switch(move) {
            case 0: // Move Up
                newY = (robots[id].y - 1 + GRID_SIZE) % GRID_SIZE;
                break;
            case 1: // Move Down
                newY = (robots[id].y + 1) % GRID_SIZE;
                break;
            case 2: // Move Left
                newX = (robots[id].x - 1 + GRID_SIZE) % GRID_SIZE;
                break;
            case 3: // Move Right
                newX = (robots[id].x + 1) % GRID_SIZE;
                break;
        }

        // Update position in a thread-safe manner
        robots[id].x = newX;
        robots[id].y = newY;

        pthread_mutex_unlock(&lock);
        printGrid();

        // Sleep for a second before next move
        sleep(1);
    }

    return NULL;
}

void deactivateRobot(int id) {
    pthread_mutex_lock(&lock);
    robots[id].active = false;
    pthread_mutex_unlock(&lock);
}

int main() {
    srand(time(NULL));
    pthread_t threads[ROBOT_COUNT];
    pthread_mutex_init(&lock, NULL);

    initializeRobots();
    printGrid();

    for (int i = 0; i < ROBOT_COUNT; i++) {
        int *arg = malloc(sizeof(*arg));
        *arg = i;
        pthread_create(&threads[i], NULL, moveRobot, arg);
    }

    // Let the robots move for 10 seconds
    sleep(10);

    // Deactivate all robots after the time period
    for (int i = 0; i < ROBOT_COUNT; i++) {
        deactivateRobot(i);
    }

    // Wait for all robot threads to complete
    for (int i = 0; i < ROBOT_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    printf("\nAll robots have been deactivated.\n");

    return 0;
}