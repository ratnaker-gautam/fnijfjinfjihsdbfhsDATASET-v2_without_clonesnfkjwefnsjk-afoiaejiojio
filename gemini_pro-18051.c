//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: excited
// Brace yourselves, folks, for the epic adventure of a robot on a conquest to navigate its domain!

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define our robot's realm
#define ROWS 10
#define COLS 10

// Let's create a map of this marvelous domain
char map[ROWS][COLS];

// Now, let's equip our robot with its movement capabilities
typedef enum {
    NORTH,
    EAST,
    SOUTH,
    WEST
} Direction;

// An array of our robot's navigation maneuvers
char moves[] = "NESW";

// Let's give our robot life by placing it in the domain
int robot_row = 0;
int robot_col = 0;
Direction robot_dir = NORTH;

// Function to display the robot's current position and orientation
void displayRobot() {
    printf("Robot at: (%d, %d) facing %c\n", robot_row, robot_col, moves[robot_dir]);
}

// Function to move the robot forward one step
void moveForward() {
    switch (robot_dir) {
        case NORTH:
            robot_row--;
            break;
        case EAST:
            robot_col++;
            break;
        case SOUTH:
            robot_row++;
            break;
        case WEST:
            robot_col--;
            break;
    }
}

// Function to turn the robot left
void turnLeft() {
    robot_dir = (robot_dir + 1) % 4;
}

// Function to turn the robot right
void turnRight() {
    robot_dir = (robot_dir + 3) % 4;
}

// Function to check if the robot can move forward
bool canMoveForward() {
    switch (robot_dir) {
        case NORTH:
            return robot_row > 0;
        case EAST:
            return robot_col < COLS - 1;
        case SOUTH:
            return robot_row < ROWS - 1;
        case WEST:
            return robot_col > 0;
    }
}

// Time for our robot's thrilling adventure!
int main() {
    // Initialize the map
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            map[i][j] = '.';
        }
    }

    // Set boundaries
    for (int i = 0; i < COLS; i++) {
        map[0][i] = '#';
        map[ROWS - 1][i] = '#';
    }
    for (int i = 0; i < ROWS; i++) {
        map[i][0] = '#';
        map[i][COLS - 1] = '#';
    }

    // Display the initial state of the domain
    printf("Initial Domain:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }

    // Begin the robot's exploration
    int steps = 0; // Counting the robot's heroic steps
    while (canMoveForward()) {
        // Display the robot's position and direction
        displayRobot();

        // Mark the robot's path on the map
        map[robot_row][robot_col] = 'O';

        // Make the robot move forward one step
        moveForward();

        // Increment the step count
        steps++;
    }

    // Display the final state of the domain
    printf("Domain after Exploration:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }

    // Celebrate the robot's successful adventure
    printf("Congratulations! The robot explored %d steps!\n", steps);

    return 0;
}