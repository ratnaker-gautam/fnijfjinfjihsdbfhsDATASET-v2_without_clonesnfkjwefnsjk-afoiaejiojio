//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: invasive
#include <stdio.h>
#include <stdbool.h>

#define MAX_ANGLE 360
#define MAX_SPEED 30

// Structure to represent the vehicle
typedef struct {
    int angle;
    int speed;
} Vehicle;

// Function to move the vehicle
void moveVehicle(Vehicle* v) {
    if (v->speed > 0) {
        v->angle += v->speed;
    } else if (v->speed < 0) {
        v->angle -= v->speed;
    }
}

// Function to simulate a remote control
void simulateRC(Vehicle* v) {
    printf("Vehicle is moving...\n");
    for (int i = 0; i < 1000; i++) {
        moveVehicle(v);
        printf("Angle: %d, Speed: %d\n", v->angle, v->speed);
        if (v->angle == MAX_ANGLE) {
            v->angle = 0;
        } else if (v->angle == 0) {
            v->angle = MAX_ANGLE;
        }
        if (v->speed == 0) {
            v->speed = MAX_SPEED;
        } else if (v->speed == MAX_SPEED) {
            v->speed = 0;
        }
    }
    printf("Simulation complete.\n");
}

int main() {
    // Create the vehicle
    Vehicle v = {0, 0};

    // Simulate the remote control
    simulateRC(&v);

    return 0;
}