//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the remote control vehicle's speed and direction
#define SPEED 10
#define LEFT 1
#define RIGHT 2
#define FORWARD 3
#define BACKWARD 4
#define STOP 5

// Define the remote control vehicle's position and direction
int x = 0, y = 0, dir = 1;

// Define the remote control vehicle's movement functions
void move_left() {
    if (dir!= LEFT) {
        dir = LEFT;
        printf("Moving left\n");
    }
}

void move_right() {
    if (dir!= RIGHT) {
        dir = RIGHT;
        printf("Moving right\n");
    }
}

void move_forward() {
    if (dir!= FORWARD) {
        dir = FORWARD;
        printf("Moving forward\n");
    }
}

void move_backward() {
    if (dir!= BACKWARD) {
        dir = BACKWARD;
        printf("Moving backward\n");
    }
}

void stop() {
    if (dir!= STOP) {
        dir = STOP;
        printf("Stopping\n");
    }
}

// Define the remote control vehicle's main function
int main() {
    // Initialize the remote control vehicle's position and direction
    x = 0;
    y = 0;
    dir = 1;

    // Generate a random starting position for the remote control vehicle
    srand(time(NULL));
    x = rand() % 100;
    y = rand() % 100;

    // Print the remote control vehicle's starting position
    printf("Starting position: (%d, %d)\n", x, y);

    // Simulate the remote control vehicle's movement
    while (1) {
        printf("Current position: (%d, %d)\n", x, y);

        // Get user input for the remote control vehicle's movement
        int input = rand() % 5;

        // Move the remote control vehicle based on user input
        switch (input) {
            case LEFT:
                move_left();
                break;
            case RIGHT:
                move_right();
                break;
            case FORWARD:
                move_forward();
                break;
            case BACKWARD:
                move_backward();
                break;
            case STOP:
                stop();
                break;
        }

        // Update the remote control vehicle's position
        if (dir == LEFT) {
            x--;
        } else if (dir == RIGHT) {
            x++;
        } else if (dir == FORWARD) {
            y++;
        } else if (dir == BACKWARD) {
            y--;
        }
    }

    return 0;
}