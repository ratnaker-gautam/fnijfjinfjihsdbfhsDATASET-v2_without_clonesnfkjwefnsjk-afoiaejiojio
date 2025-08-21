//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_DISTANCE 100
#define MAX_VEHICLES 5
#define COMMAND_BUFFER 50

typedef struct {
    char name[20];
    int distance_traveled;
    int speed;
    int active;
} Vehicle;

void initializeVehicles(Vehicle vehicles[], int size) {
    for (int i = 0; i < size; i++) {
        snprintf(vehicles[i].name, sizeof(vehicles[i].name), "Vehicle_%d", i + 1);
        vehicles[i].distance_traveled = 0;
        vehicles[i].speed = (rand() % 10) + 1; // Random speed between 1 to 10
        vehicles[i].active = 1;
    }
}

void printVehicleStatus(Vehicle vehicles[], int size) {
    printf("\nVehicle Status:\n");
    for (int i = 0; i < size; i++) {
        if (vehicles[i].active) {
            printf("%s - Distance: %d, Speed: %d\n",
                   vehicles[i].name, vehicles[i].distance_traveled, vehicles[i].speed);
        }
    }
}

void moveVehicles(Vehicle vehicles[], int size) {
    for (int i = 0; i < size; i++) {
        if (vehicles[i].active) {
            vehicles[i].distance_traveled += vehicles[i].speed;
            if (vehicles[i].distance_traveled >= MAX_DISTANCE) {
                vehicles[i].distance_traveled = MAX_DISTANCE;
                vehicles[i].active = 0; // Vehicle stopped
            }
        }
    }
}

void controlVehicle(Vehicle vehicles[], int size, int index, int command) {
    if(index < 0 || index >= size || !vehicles[index].active) {
        printf("Invalid vehicle selected or vehicle is inactive.\n");
        return;
    }

    switch(command) {
        case 1:
            printf("%s is speeding up!\n", vehicles[index].name);
            vehicles[index].speed += 2; // Increase speed
            break;
        case 2:
            if(vehicles[index].speed > 1) {
                printf("%s is slowing down.\n", vehicles[index].name);
                vehicles[index].speed -= 1; // Decrease speed
            }
            break;
        case 3:
            printf("%s has stopped.\n", vehicles[index].name);
            vehicles[index].active = 0; // Stop the vehicle
            break;
        default:
            printf("Unknown command!\n");
    }
}

void printMenu() {
    printf("\nRemote Control Command Menu:\n");
    printf("1 - Speed up\n");
    printf("2 - Slow down\n");
    printf("3 - Stop Vehicle\n");
    printf("4 - Print vehicle status\n");
    printf("0 - Exit\n");
}

int main() {
    srand(time(NULL)); // Seed for random speed
    Vehicle vehicles[MAX_VEHICLES];
    initializeVehicles(vehicles, MAX_VEHICLES);
    
    char command_buffer[COMMAND_BUFFER];
    int command, index;
    
    while (1) {
        printMenu();
        printf("Enter command: ");
        fgets(command_buffer, COMMAND_BUFFER, stdin);
        command = atoi(command_buffer);

        if (command == 0) {
            break; // Exit the loop
        } else if (command == 4) {
            printVehicleStatus(vehicles, MAX_VEHICLES);
            continue;
        } else {
            printf("Select vehicle (1 to %d): ", MAX_VEHICLES);
            fgets(command_buffer, COMMAND_BUFFER, stdin);
            index = atoi(command_buffer) - 1; // Adjust for zero-based index
            
            controlVehicle(vehicles, MAX_VEHICLES, index, command);
        }

        // Move vehicles after each command
        moveVehicles(vehicles, MAX_VEHICLES);
        sleep(1); // pause for a moment to simulate movement
    }
    
    printf("Simulation ended. Final status:\n");
    printVehicleStatus(vehicles, MAX_VEHICLES);
    
    return 0;
}