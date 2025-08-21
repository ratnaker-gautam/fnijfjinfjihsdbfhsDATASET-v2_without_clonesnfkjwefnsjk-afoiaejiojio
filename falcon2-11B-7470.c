//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to move the drone forward
void moveForward() {
    printf("Moving forward...\n");
    sleep(1);
}

// Function to move the drone backward
void moveBackward() {
    printf("Moving backward...\n");
    sleep(1);
}

// Function to move the drone left
void moveLeft() {
    printf("Moving left...\n");
    sleep(1);
}

// Function to move the drone right
void moveRight() {
    printf("Moving right...\n");
    sleep(1);
}

// Function to stop the drone
void stop() {
    printf("Stopping...\n");
    sleep(1);
}

int main() {
    srand(time(0));
    
    // Start the drone
    printf("Starting the drone...\n");
    sleep(1);
    
    // Move the drone forward
    printf("Moving the drone forward...\n");
    sleep(1);
    moveForward();
    sleep(rand() % 3);
    moveBackward();
    
    // Move the drone left
    printf("Moving the drone left...\n");
    sleep(1);
    moveLeft();
    sleep(rand() % 3);
    moveRight();
    
    // Stop the drone
    printf("Stopping the drone...\n");
    sleep(1);
    stop();
    
    return 0;
}