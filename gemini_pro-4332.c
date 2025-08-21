//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define X_MAX 100
#define Y_MAX 100
#define STEP_SIZE 5

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
} robot_t;

robot_t robot;

pthread_mutex_t mutex;

void *move_robot(void *ptr) {
    while (1) {
        pthread_mutex_lock(&mutex);
        
        // Calculate the new position of the robot
        robot.x += robot.dx;
        robot.y += robot.dy;

        // Check if the robot has reached the edge of the table
        if (robot.x < 0 || robot.x >= X_MAX) {
            robot.dx *= -1;
        }
        if (robot.y < 0 || robot.y >= Y_MAX) {
            robot.dy *= -1;
        }
        
        pthread_mutex_unlock(&mutex);
        
        // Sleep for a short period of time
        usleep(10000);
    }
}

int main() {
    // Initialize the robot's position and direction
    robot.x = X_MAX / 2;
    robot.y = Y_MAX / 2;
    robot.dx = STEP_SIZE;
    robot.dy = STEP_SIZE;

    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create a thread to move the robot
    pthread_t thread;
    pthread_create(&thread, NULL, move_robot, NULL);

    // Main loop
    while (1) {
        // Print the robot's position
        pthread_mutex_lock(&mutex);
        printf("Robot position: (%d, %d)\n", robot.x, robot.y);
        pthread_mutex_unlock(&mutex);
        
        // Sleep for a short period of time
        usleep(10000);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}