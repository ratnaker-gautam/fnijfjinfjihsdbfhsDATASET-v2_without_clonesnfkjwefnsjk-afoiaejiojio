//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the vehicle struct
typedef struct {
    char name[10];
    int speed;
    int direction;
} Vehicle;

// Define the remote control struct
typedef struct {
    char name[10];
    int signal;
} RemoteControl;

// Define the function prototypes
void initVehicle(Vehicle* vehicle);
void initRemoteControl(RemoteControl* remoteControl);
void moveVehicle(Vehicle* vehicle, RemoteControl* remoteControl);
void turnVehicle(Vehicle* vehicle, RemoteControl* remoteControl);
void stopVehicle(Vehicle* vehicle);

// Define the main function
int main() {
    Vehicle vehicle;
    RemoteControl remoteControl;

    initVehicle(&vehicle);
    initRemoteControl(&remoteControl);

    moveVehicle(&vehicle, &remoteControl);
    turnVehicle(&vehicle, &remoteControl);
    stopVehicle(&vehicle);

    return 0;
}

// Define the initVehicle function
void initVehicle(Vehicle* vehicle) {
    strcpy(vehicle->name, "Car");
    vehicle->speed = 0;
    vehicle->direction = 0;
}

// Define the initRemoteControl function
void initRemoteControl(RemoteControl* remoteControl) {
    strcpy(remoteControl->name, "RC");
    remoteControl->signal = 0;
}

// Define the moveVehicle function
void moveVehicle(Vehicle* vehicle, RemoteControl* remoteControl) {
    printf("Moving the %s vehicle...\n", vehicle->name);
    printf("Remote control signal: %d\n", remoteControl->signal);
    vehicle->speed += remoteControl->signal;
}

// Define the turnVehicle function
void turnVehicle(Vehicle* vehicle, RemoteControl* remoteControl) {
    printf("Turning the %s vehicle...\n", vehicle->name);
    printf("Remote control signal: %d\n", remoteControl->signal);
    vehicle->direction += remoteControl->signal;
}

// Define the stopVehicle function
void stopVehicle(Vehicle* vehicle) {
    printf("Stopping the %s vehicle...\n", vehicle->name);
    vehicle->speed = 0;
    vehicle->direction = 0;
}