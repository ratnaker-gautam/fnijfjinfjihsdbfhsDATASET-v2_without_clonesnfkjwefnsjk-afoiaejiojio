//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// Define robot directions
#define FORWARD 0
#define RIGHT 1
#define LEFT 2

// Define robot movements
#define MOVE_FORWARD 0
#define TURN_RIGHT 1
#define TURN_LEFT 2
#define STOP 3

// Define the robot's initial position and direction
int x = 0; // X-coordinate
int y = 0; // Y-coordinate
int direction = FORWARD; // Direction the robot is facing (0: forward, 1: right, 2: left)

// Function to move the robot forward
void move_forward() {
    switch (direction) {
        case FORWARD:
            y++;
            break;
        case RIGHT:
            x++;
            break;
        case LEFT:
            x--;
            break;
    }
}

// Function to turn the robot right
void turn_right() {
    direction = (direction + 1) % 3;
}

// Function to turn the robot left
void turn_left() {
    direction = (direction - 1) % 3;
    if (direction == -1) {
        direction = 2;
    }
}

// Function to stop the robot
void stop() {
    printf("Robot stopped at (%d, %d).\n", x, y);
}

// Function to print the robot's current position and direction
void print_status() {
    printf("Robot is at (%d, %d) facing ", x, y);
    switch (direction) {
        case FORWARD:
            printf("forward\n");
            break;
        case RIGHT:
            printf("right\n");
            break;
        case LEFT:
            printf("left\n");
            break;
    }
}

// Main function
int main() {

    // Initialize the robot's position and direction
    x = 0;
    y = 0;
    direction = FORWARD;

    // Robot movement commands
    int commands[] = {
        MOVE_FORWARD,
        TURN_RIGHT,
        MOVE_FORWARD,
        TURN_LEFT,
        MOVE_FORWARD,
        TURN_LEFT,
        MOVE_FORWARD,
        TURN_RIGHT,
        MOVE_FORWARD,
        STOP
    };

    // Execute the commands
    for (int i = 0; i < sizeof(commands) / sizeof(int); i++) {
        switch (commands[i]) {
            case MOVE_FORWARD:
                printf("Moving forward...\n");
                move_forward();
                break;
            case TURN_RIGHT:
                printf("Turning right...\n");
                turn_right();
                break;
            case TURN_LEFT:
                printf("Turning left...\n");
                turn_left();
                break;
            case STOP:
                stop();
                break;
        }
        print_status();
    }

    return 0;
}