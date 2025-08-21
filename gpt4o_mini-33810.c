//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep
#include <time.h>   // For random movements
#include <signal.h> // For handling interrupts

// Define the directions
typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP
} Direction;

// Structure to hold robot's current position
typedef struct {
    int x;
    int y;
    Direction direction;
} Robot;

// Function declarations
void initializeRobot(Robot *robot);
void moveRobot(Robot *robot);
void printPosition(Robot *robot);
void signalHandler(int signum);

// Global variable to control the robot’s movement
volatile int running = 1;

int main() {
    Robot robot;
    initializeRobot(&robot);

    // Register signal handler for graceful exit
    signal(SIGINT, signalHandler);

    // Start moving the robot
    while (running) {
        moveRobot(&robot);
        printPosition(&robot);
        usleep(500000); // Sleep for half a second for smoother movement
    }

    printf("Robot has stopped moving!\n");
    return 0;
}

// Initialize robot starting position and direction
void initializeRobot(Robot *robot) {
    robot->x = 0;
    robot->y = 0;
    robot->direction = STOP;
    printf("Initialized robot at position (%d, %d)\n", robot->x, robot->y);
}

// Function to move the robot in a random direction
void moveRobot(Robot *robot) {
    // Generate a random direction
    Direction newDirection = rand() % 5;

    // Move the robot based on the new direction
    switch (newDirection) {
        case FORWARD:
            robot->y += 1;
            robot->direction = FORWARD;
            printf("Moving FORWARD!\n");
            break;
        case BACKWARD:
            robot->y -= 1;
            robot->direction = BACKWARD;
            printf("Moving BACKWARD!\n");
            break;
        case LEFT:
            robot->x -= 1;
            robot->direction = LEFT;
            printf("Turning LEFT!\n");
            break;
        case RIGHT:
            robot->x += 1;
            robot->direction = RIGHT;
            printf("Turning RIGHT!\n");
            break;
        case STOP:
            robot->direction = STOP;
            printf("STOP! Robot is not moving.\n");
            break;
    }
}

// Function to print the current position of the robot
void printPosition(Robot *robot) {
    printf("Current Position: (%d, %d) facing ", robot->x, robot->y);
    switch (robot->direction) {
        case FORWARD: printf("FORWARD\n"); break;
        case BACKWARD: printf("BACKWARD\n"); break;
        case LEFT: printf("LEFT\n"); break;
        case RIGHT: printf("RIGHT\n"); break;
        case STOP: printf("STOP\n"); break;
    }
}

// Signal handler to stop the robot gracefully
void signalHandler(int signum) {
    running = 0; // Stop the movement loop
    printf("Received interrupt signal, shutting down...\n");
}