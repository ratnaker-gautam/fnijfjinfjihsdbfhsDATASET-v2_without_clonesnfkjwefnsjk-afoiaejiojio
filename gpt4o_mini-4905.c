//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_SPEED 100
#define MIN_SPEED 0
#define TURN_LEFT 1
#define TURN_RIGHT -1

typedef struct {
    int speed;
    int direction; // 1 for forward, -1 for backward
    float x, y; // position
} RC_Vehicle;

void init_vehicle(RC_Vehicle *vehicle) {
    vehicle->speed = 0;
    vehicle->direction = 1; // Start by moving forward
    vehicle->x = 0.0;
    vehicle->y = 0.0;
}

void set_speed(RC_Vehicle *vehicle, int speed) {
    if (speed >= MIN_SPEED && speed <= MAX_SPEED) {
        vehicle->speed = speed;
    } else {
        fprintf(stderr, "Speed must be between %d and %d.\n", MIN_SPEED, MAX_SPEED);
    }
}

void turn_vehicle(RC_Vehicle *vehicle, int turn_direction) {
    if (turn_direction == TURN_LEFT) {
        vehicle->direction = -1; // Change to backward
    } else if (turn_direction == TURN_RIGHT) {
        vehicle->direction = 1; // Change to forward
    }
}

void update_position(RC_Vehicle *vehicle, float elapsed_time) {
    float distance = vehicle->speed * elapsed_time;
    vehicle->x += distance * vehicle->direction;
}

void display_status(RC_Vehicle *vehicle) {
    printf("Current Speed: %d\n", vehicle->speed);
    printf("Current Direction: %s\n", vehicle->direction == 1 ? "Forward" : "Backward");
    printf("Current Position: (%.2f, %.2f)\n", vehicle->x, vehicle->y);
}

void simulate_remote_control(RC_Vehicle *vehicle) {
    char command;
    while (true) {
        printf("Enter command (w: accelerate, s: decelerate, a: turn left, d: turn right, q: quit): ");
        command = getchar();
        while(getchar() != '\n'); // clear the input buffer

        switch (command) {
            case 'w':
                set_speed(vehicle, vehicle->speed + 10);
                break;
            case 's':
                set_speed(vehicle, vehicle->speed - 10);
                break;
            case 'a':
                turn_vehicle(vehicle, TURN_LEFT);
                break;
            case 'd':
                turn_vehicle(vehicle, TURN_RIGHT);
                break;
            case 'q':
                return;
            default:
                printf("Invalid command. Please try again.\n");
                continue;
        }
        
        float elapsed_time = 1.0; // simulate 1 second intervals
        update_position(vehicle, elapsed_time);
        display_status(vehicle);
    }
}

int main() {
    RC_Vehicle myVehicle;
    init_vehicle(&myVehicle);
    
    printf("Welcome to the RC Vehicle Simulation!\n");
    simulate_remote_control(&myVehicle);
    
    printf("Simulation ended. Final position: (%.2f, %.2f)\n", myVehicle.x, myVehicle.y);
    return 0;
}