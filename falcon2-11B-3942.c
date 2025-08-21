//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Function to simulate the drone remote control
void simulate_drone_control(int left_stick_x, int left_stick_y, int right_stick_x, int right_stick_y) {
    // Print the current state of the left and right sticks
    printf("Left Stick: X=%d, Y=%d\n", left_stick_x, left_stick_y);
    printf("Right Stick: X=%d, Y=%d\n", right_stick_x, right_stick_y);

    // Simulate the movement of the drone based on the stick inputs
    if (left_stick_y!= 0) {
        if (left_stick_y > 0) {
            printf("Drone ascending...\n");
        } else {
            printf("Drone descending...\n");
        }
    }

    if (left_stick_x!= 0) {
        if (left_stick_x > 0) {
            printf("Drone turning left...\n");
        } else {
            printf("Drone turning right...\n");
        }
    }

    if (right_stick_y!= 0) {
        if (right_stick_y > 0) {
            printf("Drone moving forward...\n");
        } else {
            printf("Drone moving backward...\n");
        }
    }

    if (right_stick_x!= 0) {
        if (right_stick_x > 0) {
            printf("Drone turning clockwise...\n");
        } else {
            printf("Drone turning counterclockwise...\n");
        }
    }
}

int main() {
    // Simulate the left stick movement
    int left_stick_x = 0;
    int left_stick_y = 100;
    simulate_drone_control(left_stick_x, left_stick_y, 0, 0);

    // Simulate the right stick movement
    int right_stick_x = 50;
    int right_stick_y = -50;
    simulate_drone_control(0, 0, right_stick_x, right_stick_y);

    return 0;
}