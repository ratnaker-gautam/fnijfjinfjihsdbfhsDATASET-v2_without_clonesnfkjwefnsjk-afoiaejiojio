//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define NUM_ROBOTS 5
#define GRID_SIZE 10

typedef struct {
    int id;
    int x;
    int y;
} Robot;

Robot robots[NUM_ROBOTS];
char grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid and robots
void initialize() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }

    for (int i = 0; i < NUM_ROBOTS; i++) {
        robots[i].id = i;
        robots[i].x = rand() % GRID_SIZE;
        robots[i].y = rand() % GRID_SIZE;
    }
}

// Function to print the grid
void printGrid() {
    system("clear"); // Use `clear` to refresh the terminal in Linux
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to move the robot
void *moveRobot(void *arg) {
    int id = *((int *)arg);
    Robot *robot = &robots[id];

    while (1) {
        grid[robot->x][robot->y] = '.'; // Clear previous position

        // Generate random movement
        int moveDirection = rand() % 4;

        switch (moveDirection) {
            case 0: // Move up
                if (robot->x > 0) robot->x--;
                break;
            case 1: // Move down
                if (robot->x < GRID_SIZE - 1) robot->x++;
                break;
            case 2: // Move left
                if (robot->y > 0) robot->y--;
                break;
            case 3: // Move right
                if (robot->y < GRID_SIZE - 1) robot->y++;
                break;
        }

        grid[robot->x][robot->y] = 'R'; // Mark new position
        printf("Robot %d moved to (%d, %d)\n", robot->id, robot->x, robot->y);
        printGrid();
        
        usleep(500000); // Pause for half a second
    }
    return NULL;
}

// Main function
int main() {
    srand(time(NULL));
    initialize();

    pthread_t robotThreads[NUM_ROBOTS];
    int robotIds[NUM_ROBOTS];

    // Create robot threads
    for (int i = 0; i < NUM_ROBOTS; i++) {
        robotIds[i] = i;
        pthread_create(&robotThreads[i], NULL, moveRobot, &robotIds[i]);
    }

    // Join threads (in practice, this won't ever happen since the movement is infinite)
    for (int i = 0; i < NUM_ROBOTS; i++) {
        pthread_join(robotThreads[i], NULL);
    }

    return 0;
}