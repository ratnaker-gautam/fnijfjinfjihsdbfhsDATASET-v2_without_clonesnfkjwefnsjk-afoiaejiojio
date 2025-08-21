//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_ROBOTS 3
#define GRID_SIZE 10

typedef struct {
    int id;
    int x;
    int y;
    int steps;
} Robot;

void *robot_movement(void *arg) {
    Robot *robot = (Robot *)arg;
    int direction;
    
    while (robot->steps > 0) {
        direction = rand() % 4; // Random direction: 0=up, 1=down, 2=left, 3=right
        
        // Move based on chosen direction
        switch (direction) {
            case 0: // Up
                if (robot->y > 0) {
                    robot->y--;
                }
                break;
            case 1: // Down
                if (robot->y < GRID_SIZE - 1) {
                    robot->y++;
                }
                break;
            case 2: // Left
                if (robot->x > 0) {
                    robot->x--;
                }
                break;
            case 3: // Right
                if (robot->x < GRID_SIZE - 1) {
                    robot->x++;
                }
                break;
        }

        // Print current position
        printf("Robot %d moved to (%d, %d)\n", robot->id, robot->x, robot->y);
        sleep(1); // Sleep for a second for visualization
        
        robot->steps--;
    }

    printf("Robot %d has finished moving.\n", robot->id);
    return NULL;
}

void initialize_robots(Robot robots[]) {
    for (int i = 0; i < NUM_ROBOTS; i++) {
        robots[i].id = i + 1;
        robots[i].x = rand() % GRID_SIZE; // Random initial position
        robots[i].y = rand() % GRID_SIZE; // Random initial position
        robots[i].steps = 10; // Number of steps to take
    }
}

int main() {
    srand(time(NULL));
    
    Robot robots[NUM_ROBOTS];
    pthread_t threads[NUM_ROBOTS];

    // Initialize robots
    initialize_robots(robots);
    
    // Create threads for each robot
    for (int i = 0; i < NUM_ROBOTS; i++) {
        if (pthread_create(&threads[i], NULL, robot_movement, (void *)&robots[i]) != 0) {
            fprintf(stderr, "Error creating thread for robot %d\n", robots[i].id);
            exit(EXIT_FAILURE);
        }
    }
    
    // Wait for all robots to finish
    for (int i = 0; i < NUM_ROBOTS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All robots have completed their movements.\n");
    return 0;
}