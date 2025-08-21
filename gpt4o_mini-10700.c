//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <termios.h>
#include <fcntl.h>

#define NUM_ROBOTS 2
#define GRID_SIZE 10

typedef struct {
    int id;
    int x;
    int y;
    char name[25];
} Robot;

Robot robots[NUM_ROBOTS];
pthread_mutex_t mutex;

void* moveRobot(void* arg) {
    Robot* robot = (Robot*)arg;

    while (1) {
        int direction = rand() % 4; // 0: up, 1: down, 2: left, 3: right

        pthread_mutex_lock(&mutex);
        
        // Print current position
        printf("Robot %s (ID: %d) is at (%d, %d)\n", robot->name, robot->id, robot->x, robot->y);

        // Update position based on direction
        switch (direction) {
            case 0: // Up
                if (robot->x > 0) robot->x--;
                break;
            case 1: // Down
                if (robot->x < GRID_SIZE - 1) robot->x++;
                break;
            case 2: // Left
                if (robot->y > 0) robot->y--;
                break;
            case 3: // Right
                if (robot->y < GRID_SIZE - 1) robot->y++;
                break;
        }
        
        sleep(1);  // Move every second
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void printGrid() {
    while (1) {
        pthread_mutex_lock(&mutex);
        system("clear"); // Clear the terminal screen

        char grid[GRID_SIZE][GRID_SIZE] = { ' ' }; // Empty grid

        // Mark robots on the grid
        for (int i = 0; i < NUM_ROBOTS; i++) {
            grid[robots[i].x][robots[i].y] = robots[i].name[0]; // Mark robot's initial letter
        }

        // Print the grid
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                printf("[%c]", grid[i][j]);
            }
            printf("\n");
        }
        pthread_mutex_unlock(&mutex);
        sleep(1); // Update the grid every second
    }
}

int main() {
    pthread_t threads[NUM_ROBOTS];
    pthread_mutex_init(&mutex, NULL);
    
    // Initialize robots
    for (int i = 0; i < NUM_ROBOTS; i++) {
        robots[i].id = i;
        robots[i].x = rand() % GRID_SIZE;
        robots[i].y = rand() % GRID_SIZE;
        snprintf(robots[i].name, sizeof(robots[i].name), "Robot%d", i);
    }

    // Create threads for each robot
    for (int i = 0; i < NUM_ROBOTS; i++) {
        pthread_create(&threads[i], NULL, moveRobot, (void*)&robots[i]);
    }

    // Create and run the grid printing thread
    pthread_t gridThread;
    pthread_create(&gridThread, NULL, (void*)printGrid, NULL);

    // Join threads (this will never return due to infinite loops)
    for (int i = 0; i < NUM_ROBOTS; i++) {
        pthread_join(threads[i], NULL);
    }
    pthread_join(gridThread, NULL);
  
    // Cleanup
    pthread_mutex_destroy(&mutex);
    return 0;
}