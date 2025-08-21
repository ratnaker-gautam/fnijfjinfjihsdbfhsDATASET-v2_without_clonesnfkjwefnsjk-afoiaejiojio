//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 100
#define MAX_TURN 45

// Define the structure of a remote control vehicle
typedef struct {
    int speed;
    int turn;
} RCVehicle;

// Function prototypes
void moveVehicle(RCVehicle* vehicle);
void turnVehicle(RCVehicle* vehicle);
void accelerateVehicle(RCVehicle* vehicle);
void brakeVehicle(RCVehicle* vehicle);
void steerVehicle(RCVehicle* vehicle);

// Main function
int main() {
    srand(time(NULL));
    RCVehicle vehicle = {0, 0};

    while (1) {
        printf("Enter command (f/b/l/r/a/s/d): ");
        char command = getchar();

        switch (command) {
            case 'f':
                accelerateVehicle(&vehicle);
                break;
            case 'b':
                brakeVehicle(&vehicle);
                break;
            case 'l':
                turnVehicle(&vehicle);
                break;
            case 'r':
                turnVehicle(&vehicle);
                break;
            case 'a':
                accelerateVehicle(&vehicle);
                steerVehicle(&vehicle);
                break;
            case's':
                brakeVehicle(&vehicle);
                steerVehicle(&vehicle);
                break;
            case 'd':
                accelerateVehicle(&vehicle);
                brakeVehicle(&vehicle);
                break;
            default:
                printf("Invalid command\n");
        }

        moveVehicle(&vehicle);
    }

    return 0;
}

// Move the vehicle forward based on its speed
void moveVehicle(RCVehicle* vehicle) {
    printf("Vehicle moving forward...\n");
    vehicle->speed += 10;
    if (vehicle->speed > MAX_SPEED) {
        vehicle->speed = MAX_SPEED;
    }
}

// Turn the vehicle left or right based on its turn angle
void turnVehicle(RCVehicle* vehicle) {
    printf("Vehicle turning...\n");
    vehicle->turn += 10;
    if (vehicle->turn > MAX_TURN || vehicle->turn < -MAX_TURN) {
        vehicle->turn = 0;
    }
}

// Accelerate the vehicle by increasing its speed
void accelerateVehicle(RCVehicle* vehicle) {
    printf("Vehicle accelerating...\n");
    vehicle->speed += 20;
    if (vehicle->speed > MAX_SPEED) {
        vehicle->speed = MAX_SPEED;
    }
}

// Brake the vehicle by decreasing its speed
void brakeVehicle(RCVehicle* vehicle) {
    printf("Vehicle braking...\n");
    vehicle->speed -= 20;
    if (vehicle->speed < 0) {
        vehicle->speed = 0;
    }
}

// Steer the vehicle left or right based on its turn angle
void steerVehicle(RCVehicle* vehicle) {
    printf("Vehicle steering...\n");
    vehicle->turn += 20;
    if (vehicle->turn > MAX_TURN || vehicle->turn < -MAX_TURN) {
        vehicle->turn = 0;
    }
}