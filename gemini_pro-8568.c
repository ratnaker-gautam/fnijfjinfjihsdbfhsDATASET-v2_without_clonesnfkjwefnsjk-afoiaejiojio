//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the robot's movement directions
#define FORWARD 1
#define BACKWARD -1
#define LEFT 0
#define RIGHT 2

// Define the robot's state
typedef struct {
    int x;  // The robot's X coordinate
    int y;  // The robot's Y coordinate
    int direction;  // The robot's current direction
} Robot;

// Initialize the robot's state
Robot robot = {0, 0, FORWARD};

// Generate a random number between min and max
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Move the robot in the given direction
void move_robot(Robot *robot, int direction) {
    switch (direction) {
        case FORWARD:
            robot->y++;
            break;
        case BACKWARD:
            robot->y--;
            break;
        case LEFT:
            robot->x--;
            break;
        case RIGHT:
            robot->x++;
            break;
    }
}

// Print the robot's current state
void print_robot(Robot *robot) {
    printf("The robot is at (%d, %d) and facing %s.\n", robot->x, robot->y, robot->direction == FORWARD ? "north" : robot->direction == BACKWARD ? "south" : robot->direction == LEFT ? "west" : "east");
}

// Main function
int main() {
    // Set the random seed
    srand(time(NULL));

    // Move the robot 100 times
    for (int i = 0; i < 100; i++) {
        // Generate a random direction
        int direction = rand_range(LEFT, RIGHT);

        // Move the robot in the given direction
        move_robot(&robot, direction);

        // Print the robot's current state
        print_robot(&robot);
    }

    return 0;
}