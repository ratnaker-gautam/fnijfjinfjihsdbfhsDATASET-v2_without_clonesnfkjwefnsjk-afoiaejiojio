//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_SPEED 100
#define MIN_SPEED 0

typedef struct {
    char name[50];
    int speed; // Speed in percentage (0-100)
    bool is_moving;
} RC_Vehicle;

void initialize_vehicle(RC_Vehicle *vehicle, const char *name) {
    strncpy(vehicle->name, name, sizeof(vehicle->name)-1);
    vehicle->speed = 0;
    vehicle->is_moving = false;
}

void accelerate(RC_Vehicle *vehicle, int amount) {
    vehicle->speed += amount;
    if (vehicle->speed > MAX_SPEED) {
        vehicle->speed = MAX_SPEED;
    }
    vehicle->is_moving = (vehicle->speed > 0);
}

void decelerate(RC_Vehicle *vehicle, int amount) {
    vehicle->speed -= amount;
    if (vehicle->speed < MIN_SPEED) {
        vehicle->speed = MIN_SPEED;
    }
    vehicle->is_moving = (vehicle->speed > 0);
}

void stop(RC_Vehicle *vehicle) {
    vehicle->speed = 0;
    vehicle->is_moving = false;
}

void display_status(const RC_Vehicle *vehicle) {
    printf("Vehicle: %s\n", vehicle->name);
    printf("Speed: %d%%\n", vehicle->speed);
    printf("Status: %s\n", vehicle->is_moving ? "Moving" : "Stopped");
}

void simulate_movement(RC_Vehicle *vehicle) {
    for (int i = 0; i < 5; i++) {
        if (vehicle->is_moving) {
            printf("Current Speed: %d%%\n", vehicle->speed);
            sleep(1);
        } else {
            printf("The vehicle is stationary.\n");
            sleep(1);
        }
    }
}

int main() {
    RC_Vehicle myCar;
    initialize_vehicle(&myCar, "Robo Racer");

    display_status(&myCar);
    
    printf("Accelerating...\n");
    accelerate(&myCar, 30);
    simulate_movement(&myCar);

    printf("\nAccelerating...\n");
    accelerate(&myCar, 50);
    simulate_movement(&myCar);

    printf("\nDecelerating...\n");
    decelerate(&myCar, 40);
    simulate_movement(&myCar);
    
    printf("\nStopping...\n");
    stop(&myCar);
    display_status(&myCar);

    printf("\nExiting simulation...\n");
    return 0;
}