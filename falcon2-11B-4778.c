//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BUILDING_HEIGHT 10
#define ELEVATOR_SPEED 1

int main() {
    // Creating an array to represent the elevator floors
    int elevator[BUILDING_HEIGHT] = {0};

    // Creating an array to represent the passengers waiting at each floor
    int passengers[BUILDING_HEIGHT] = {0};

    // Creating an array to represent the elevator's current floor
    int currentFloor = 0;

    // Creating an array to represent the elevator's current direction
    int direction = 0; // 0 = up, 1 = down

    // Creating an array to represent the elevator's current speed
    int speed = 0;

    // Creating an array to represent the elevator's current floor
    int currentSpeed = 0;

    srand(time(NULL)); // Seed the random number generator

    // Print initial message
    printf("Welcome to the C Elevator Simulation!\n");

    // Loop until the elevator reaches the top floor
    while (currentFloor < BUILDING_HEIGHT - 1) {

        // Check if there are any passengers waiting at the current floor
        if (passengers[currentFloor] > 0) {

            // Randomly decide if the elevator should go up or down
            int direction = (rand() % 2) + 1;

            // Increment the number of passengers on the elevator
            passengers[currentFloor]--;

            // Decrement the number of passengers waiting at the current floor
            passengers[currentFloor + direction]++;

            // Update the elevator's current floor and direction
            currentFloor += direction * ELEVATOR_SPEED;
            direction = -direction;

            // Update the elevator's current speed
            currentSpeed = (currentSpeed + ELEVATOR_SPEED) % 2;

            // Print the current state of the elevator
            printf("Current floor: %d\n", currentFloor);
            printf("Current direction: %d\n", direction);
            printf("Current speed: %d\n", currentSpeed);
        } else {

            // Move the elevator to the next floor
            currentFloor++;

            // Update the elevator's current speed
            currentSpeed = (currentSpeed + ELEVATOR_SPEED) % 2;

            // Print the current state of the elevator
            printf("Current floor: %d\n", currentFloor);
            printf("Current direction: %d\n", direction);
            printf("Current speed: %d\n", currentSpeed);
        }
    }

    // Print the final state of the elevator
    printf("The elevator has reached the top floor!\n");
    printf("Current floor: %d\n", currentFloor);
    printf("Current direction: %d\n", direction);
    printf("Current speed: %d\n", currentSpeed);

    // Exit the program
    return 0;
}