//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_VEHICLES 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    float x;
    float y;
    float speed;
} Vehicle;

void initializeVehicle(Vehicle *v, const char *name) {
    strncpy(v->name, name, MAX_NAME_LENGTH);
    v->x = 0.0f;
    v->y = 0.0f;
    v->speed = 0.0f;
}

void displayVehicleInfo(const Vehicle *v) {
    printf("Vehicle Name: %s\n", v->name);
    printf("Current Position: (%.2f, %.2f)\n", v->x, v->y);
    printf("Current Speed: %.2f\n", v->speed);
}

void moveVehicle(Vehicle *v, float time) {
    v->x += v->speed * time;
    v->y += v->speed * time;
}

void changeSpeed(Vehicle *v, float newSpeed) {
    v->speed = newSpeed;
}

void listVehicles(const Vehicle vehicles[], int count) {
    printf("\nList of Vehicles:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, vehicles[i].name);
    }
}

void simulate(Vehicle vehicles[], int count) {
    char command[20];
    float time = 0.0f;
    
    while(1) {
        printf("\nEnter command (move/change/list/quit): ");
        scanf("%s", command);

        if (strcmp(command, "move") == 0) {
            printf("Enter time duration for movement: ");
            scanf("%f", &time);
            for (int i = 0; i < count; i++) {
                moveVehicle(&vehicles[i], time);
                printf("%s moved for %.2f seconds.\n", vehicles[i].name, time);
            }
        } else if (strcmp(command, "change") == 0) {
            int index;
            float newSpeed;
            printf("Enter vehicle index to change speed (1-%d): ", count);
            scanf("%d", &index);
            if (index < 1 || index > count) {
                printf("Invalid index!\n");
                continue;
            }
            printf("Enter new speed for %s: ", vehicles[index - 1].name);
            scanf("%f", &newSpeed);
            changeSpeed(&vehicles[index - 1], newSpeed);
            printf("%s speed changed to %.2f\n", vehicles[index - 1].name, newSpeed);
        } else if (strcmp(command, "list") == 0) {
            listVehicles(vehicles, count);
        } else if (strcmp(command, "quit") == 0) {
            printf("Exiting simulation...\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }

        for (int i = 0; i < count; i++) {
            displayVehicleInfo(&vehicles[i]);
        }

        sleep(1); // Pause for a moment before the next command.
    }
}

int main() {
    Vehicle vehicles[MAX_VEHICLES];
    int vehicleCount = 0;

    initializeVehicle(&vehicles[vehicleCount++], "Car");
    initializeVehicle(&vehicles[vehicleCount++], "Truck");
    initializeVehicle(&vehicles[vehicleCount++], "Bike");
    initializeVehicle(&vehicles[vehicleCount++], "Drone");

    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    simulate(vehicles, vehicleCount);
    
    return 0;
}