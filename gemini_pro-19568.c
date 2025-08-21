//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

// Define the robot's dimensions
#define ROBOT_WIDTH 10
#define ROBOT_HEIGHT 10

// Define the grid dimensions
#define GRID_WIDTH 100
#define GRID_HEIGHT 100

// Define the robot's speed
#define ROBOT_SPEED 1

// Define the number of obstacles
#define NUM_OBSTACLES 10

// Define the obstacles
int obstacles[NUM_OBSTACLES][2] = {
    {10, 10},
    {20, 20},
    {30, 30},
    {40, 40},
    {50, 50},
    {60, 60},
    {70, 70},
    {80, 80},
    {90, 90},
    {100, 100}
};

// Function to move the robot
void move_robot(int *x, int *y, int direction) {
    switch (direction) {
        case 0: // Up
            *y -= ROBOT_SPEED;
            break;
        case 1: // Right
            *x += ROBOT_SPEED;
            break;
        case 2: // Down
            *y += ROBOT_SPEED;
            break;
        case 3: // Left
            *x -= ROBOT_SPEED;
            break;
    }
}

// Function to check if the robot has collided with an obstacle
int check_collision(int x, int y) {
    for (int i = 0; i < NUM_OBSTACLES; i++) {
        if (x >= obstacles[i][0] && x <= obstacles[i][0] + ROBOT_WIDTH && y >= obstacles[i][1] && y <= obstacles[i][1] + ROBOT_HEIGHT) {
            return 1;
        }
    }
    return 0;
}

// Function to print the grid
void print_grid(int x, int y) {
    for (int i = 0; i < GRID_HEIGHT; i++) {
        for (int j = 0; j < GRID_WIDTH; j++) {
            if (i == y && j == x) {
                printf("R");
            } else if (check_collision(j, i)) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the robot's position
    int x = 0;
    int y = 0;

    // Initialize the robot's direction
    int direction = 0;

    // Main game loop
    while (1) {
        // Print the grid
        print_grid(x, y);

        // Get the user's input
        char input = getchar();

        // Update the robot's direction based on the user's input
        switch (input) {
            case 'w':
                direction = 0;
                break;
            case 'd':
                direction = 1;
                break;
            case 's':
                direction = 2;
                break;
            case 'a':
                direction = 3;
                break;
        }

        // Move the robot
        move_robot(&x, &y, direction);

        // Check if the robot has collided with an obstacle
        if (check_collision(x, y)) {
            printf("Game over!\n");
            break;
        }

        // Sleep for a short period of time to slow down the game
        usleep(100000);
    }

    return 0;
}