//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int main() {
    // Define the robot's initial position
    int x = 0;
    int y = 0;

    // Define the robot's movement directions
    char direction = 'U'; // Up
    char newDirection;

    // Define the robot's movement limits
    int maxX = 10;
    int maxY = 10;

    // Define the robot's movement speed
    int speed = 1;

    // Define the robot's movement counter
    int counter = 0;

    while (true) {
        // Check if the robot has reached the movement limits
        if (x >= maxX || y >= maxY || x < 0 || y < 0) {
            printf("Robot has reached the movement limits.\n");
            break;
        }

        // Check if the robot has reached its destination
        if (x == 5 && y == 5) {
            printf("Robot has reached its destination.\n");
            break;
        }

        // Move the robot based on its current direction
        switch (direction) {
            case 'U':
                y += speed;
                break;
            case 'D':
                y -= speed;
                break;
            case 'L':
                x -= speed;
                break;
            case 'R':
                x += speed;
                break;
            default:
                printf("Invalid direction.\n");
                break;
        }

        // Check if the robot has reached its destination
        if (x == 5 && y == 5) {
            printf("Robot has reached its destination.\n");
            break;
        }

        // Update the robot's direction
        switch (direction) {
            case 'U':
                newDirection = 'D';
                break;
            case 'D':
                newDirection = 'U';
                break;
            case 'L':
                newDirection = 'R';
                break;
            case 'R':
                newDirection = 'L';
                break;
            default:
                printf("Invalid direction.\n");
                break;
        }

        // Update the robot's position
        x += speed;
        y += speed;

        // Update the robot's counter
        counter++;

        // Print the robot's current position
        printf("Robot position: (%d, %d)\n", x, y);

        // Update the robot's direction
        direction = newDirection;
    }

    printf("Robot has completed %d movements.\n", counter);

    return 0;
}