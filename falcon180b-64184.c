//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: retro
#include <stdio.h>
#include <stdlib.h>

// Define the drone movement functions
void move_forward(int speed) {
    printf("Drone is moving forward at %d units per second\n", speed);
}

void move_backward(int speed) {
    printf("Drone is moving backward at %d units per second\n", speed);
}

void turn_left(int angle) {
    printf("Drone is turning left at %d degrees per second\n", angle);
}

void turn_right(int angle) {
    printf("Drone is turning right at %d degrees per second\n", angle);
}

void fly_up(int speed) {
    printf("Drone is flying up at %d units per second\n", speed);
}

void fly_down(int speed) {
    printf("Drone is flying down at %d units per second\n", speed);
}

// Define the main function
int main() {

    // Initialize the drone
    printf("Initializing drone...\n");
    printf("Drone initialized!\n\n");

    // Move the drone forward
    move_forward(5);

    // Turn the drone left
    turn_left(45);

    // Move the drone backward
    move_backward(3);

    // Turn the drone right
    turn_right(90);

    // Fly the drone up
    fly_up(10);

    // Fly the drone down
    fly_down(5);

    // Land the drone
    printf("Landing drone...\n");
    printf("Drone landed!\n");

    return 0;
}