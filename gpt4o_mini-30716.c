//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_VEHICLES 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int speed;
    int position;
    bool is_moving;
} RC_Vehicle;

void initialize_vehicle(RC_Vehicle *vehicle, const char *name, int speed) {
    strncpy(vehicle->name, name, MAX_NAME_LENGTH);
    vehicle->speed = speed;
    vehicle->position = 0;
    vehicle->is_moving = false;
}

void move_vehicle(RC_Vehicle *vehicle) {
    if (vehicle->is_moving) {
        vehicle->position += vehicle->speed;
        printf("%s is moving. Current position: %d\n", vehicle->name, vehicle->position);
    } else {
        printf("%s is not moving.\n", vehicle->name);
    }
}

void stop_vehicle(RC_Vehicle *vehicle) {
    vehicle->is_moving = false;
    printf("%s has stopped.\n", vehicle->name);
}

void print_status(const RC_Vehicle *vehicle) {
    printf("Vehicle: %s\n", vehicle->name);
    printf("Speed: %d\n", vehicle->speed);
    printf("Position: %d\n", vehicle->position);
    printf("Status: %s\n", vehicle->is_moving ? "Moving" : "Stationary");
}

void list_all_vehicles(RC_Vehicle vehicles[], int count) {
    for (int i = 0; i < count; i++) {
        print_status(&vehicles[i]);
        printf("\n");
    }
}

int main() {
    RC_Vehicle vehicles[MAX_VEHICLES];
    int vehicle_count = 0;
    char command[50];

    printf("Welcome to the RC Vehicle Control Simulator!\n");

    // Initialize some vehicles
    initialize_vehicle(&vehicles[vehicle_count++], "Racer", 5);
    initialize_vehicle(&vehicles[vehicle_count++], "Tank", 3);
    initialize_vehicle(&vehicles[vehicle_count++], "Monster Truck", 4);
    initialize_vehicle(&vehicles[vehicle_count++], "Drone", 8);

    while (true) {
        printf("Available commands: move <vehicle_idx>, stop <vehicle_idx>, status <vehicle_idx>, list, exit\n");
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "exit", 4) == 0) {
            break;
        } else if (strncmp(command, "list", 4) == 0) {
            list_all_vehicles(vehicles, vehicle_count);
        } else if (strncmp(command, "status", 6) == 0) {
            int idx;
            if (sscanf(command + 7, "%d", &idx) == 1 && idx >= 0 && idx < vehicle_count) {
                print_status(&vehicles[idx]);
            } else {
                printf("Invalid vehicle index.\n");
            }
        } else if (strncmp(command, "move", 4) == 0) {
            int idx;
            if (sscanf(command + 5, "%d", &idx) == 1 && idx >= 0 && idx < vehicle_count) {
                vehicles[idx].is_moving = true;
                move_vehicle(&vehicles[idx]);
            } else {
                printf("Invalid vehicle index.\n");
            }
        } else if (strncmp(command, "stop", 4) == 0) {
            int idx;
            if (sscanf(command + 5, "%d", &idx) == 1 && idx >= 0 && idx < vehicle_count) {
                stop_vehicle(&vehicles[idx]);
            } else {
                printf("Invalid vehicle index.\n");
            }
        } else {
            printf("Unknown command.\n");
        }

        // Simulate moving vehicles every second
        for (int i = 0; i < vehicle_count; i++) {
            move_vehicle(&vehicles[i]);
        }

        sleep(1);
    }

    printf("Exiting RC Vehicle Control Simulator. Goodbye!\n");
    return 0;
}