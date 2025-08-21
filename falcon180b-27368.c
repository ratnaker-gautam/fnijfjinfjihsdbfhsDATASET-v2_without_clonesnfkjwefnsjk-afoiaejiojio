//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define UP 'w'
#define DOWN's'
#define LEFT 'a'
#define RIGHT 'd'
#define SPEED 5

// Function to move the vehicle
void moveVehicle(int direction, int speed) {
    printf("Vehicle is moving %c with a speed of %d\n", direction, speed);
}

// Function to turn the vehicle
void turnVehicle(int direction, int speed) {
    printf("Vehicle is turning %c with a speed of %d\n", direction, speed);
}

int main() {
    srand(time(NULL)); // Initialize random seed

    int choice;
    char direction;
    int speed;

    // Main loop for the simulation
    while (1) {
        // Randomly choose between moving forward, backward, left or right
        choice = rand() % 4;

        switch (choice) {
            case 0:
                // Move forward
                direction = UP;
                speed = SPEED;
                break;
            case 1:
                // Move backward
                direction = DOWN;
                speed = SPEED;
                break;
            case 2:
                // Turn left
                direction = LEFT;
                speed = SPEED;
                break;
            case 3:
                // Turn right
                direction = RIGHT;
                speed = SPEED;
                break;
        }

        // Call appropriate function based on choice
        if (choice == 0 || choice == 1) {
            moveVehicle(direction, speed);
        } else {
            turnVehicle(direction, speed);
        }

        // Wait for 1 second before making another move
        sleep(1);
    }

    return 0;
}