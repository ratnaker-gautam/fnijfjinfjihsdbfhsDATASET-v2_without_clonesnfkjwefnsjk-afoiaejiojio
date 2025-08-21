//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the structure of a remote control vehicle
typedef struct {
    char name[50];
    int speed;
    int direction;
    int batteryLevel;
    int signalStrength;
} Vehicle;

// Function prototypes
void createVehicle(Vehicle* v);
void driveVehicle(Vehicle* v);
void displayVehicleInfo(Vehicle* v);
int main() {
    srand(time(NULL));

    // Create a new remote control vehicle
    Vehicle myVehicle;
    createVehicle(&myVehicle);

    // Drive the vehicle around for a bit
    driveVehicle(&myVehicle);

    // Display the current status of the vehicle
    displayVehicleInfo(&myVehicle);

    return 0;
}

// Create a new remote control vehicle with random attributes
void createVehicle(Vehicle* v) {
    strcpy(v->name, "My Vehicle");
    v->speed = rand() % 11;
    v->direction = rand() % 360;
    v->batteryLevel = rand() % 101;
    v->signalStrength = rand() % 101;
}

// Drive the remote control vehicle around for a bit
void driveVehicle(Vehicle* v) {
    int i;
    for (i = 0; i < 10; i++) {
        v->direction += rand() % 11 - 5;
        if (v->direction < 0) {
            v->direction += 360;
        }
        v->speed += rand() % 11 - 5;
        if (v->speed < 0) {
            v->speed = 0;
        }
        printf("Driving at %d degrees with a speed of %d\n", v->direction, v->speed);
        sleep(1);
    }
}

// Display the current status of the remote control vehicle
void displayVehicleInfo(Vehicle* v) {
    printf("Name: %s\n", v->name);
    printf("Speed: %d\n", v->speed);
    printf("Direction: %d degrees\n", v->direction);
    printf("Battery Level: %d%%\n", v->batteryLevel);
    printf("Signal Strength: %d%%\n", v->signalStrength);
}