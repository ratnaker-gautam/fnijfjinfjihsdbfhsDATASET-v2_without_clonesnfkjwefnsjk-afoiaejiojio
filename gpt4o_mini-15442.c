//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_VEHICLES 10
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int position;
    int speed;
    int is_moving;
} RC_Vehicle;

void initialize_vehicle(RC_Vehicle *vehicle, const char *name) {
    strncpy(vehicle->name, name, NAME_LENGTH - 1);
    vehicle->position = 0;
    vehicle->speed = 0;
    vehicle->is_moving = 0;
}

void start_vehicle(RC_Vehicle *vehicle, int speed) {
    if (speed >= 0) {
        vehicle->speed = speed;
        vehicle->is_moving = 1;
        printf("%s started moving at speed %d.\n", vehicle->name, speed);
    } else {
        printf("Speed cannot be negative!\n");
    }
}

void stop_vehicle(RC_Vehicle *vehicle) {
    vehicle->speed = 0;
    vehicle->is_moving = 0;
    printf("%s has stopped.\n", vehicle->name);
}

void move_vehicle(RC_Vehicle *vehicle) {
    if (vehicle->is_moving) {
        vehicle->position += vehicle->speed;
        printf("%s is at position %d.\n", vehicle->name, vehicle->position);
    } else {
        printf("%s is not moving.\n", vehicle->name);
    }
}

void display_vehicle_info(const RC_Vehicle *vehicle) {
    printf("Vehicle Name: %s\n", vehicle->name);
    printf("Current Position: %d\n", vehicle->position);
    printf("Current Speed: %d\n", vehicle->speed);
    printf("Is Moving: %s\n", vehicle->is_moving ? "Yes" : "No");
}

int main() {
    RC_Vehicle vehicles[MAX_VEHICLES];
    int vehicle_count = 0;
    char command[50];

    // Initialize some vehicles
    initialize_vehicle(&vehicles[vehicle_count++], "Race Car");
    initialize_vehicle(&vehicles[vehicle_count++], "Monster Truck");
    initialize_vehicle(&vehicles[vehicle_count++], "Speed Boat");

    while (1) {
        printf("Enter command (start <vehicle> <speed>/stop <vehicle>/move <vehicle>/info <vehicle>/quit): ");
        fgets(command, sizeof(command), stdin);
        
        char cmd[10], vehicle_name[NAME_LENGTH];
        int speed;

        sscanf(command, "%s %s %d", cmd, vehicle_name, &speed);

        int i;
        for (i = 0; i < vehicle_count; i++) {
            if (strcmp(vehicles[i].name, vehicle_name) == 0) {
                break;
            }
        }

        if (i == vehicle_count) {
            printf("Vehicle not found.\n");
            continue;
        }

        if (strcmp(cmd, "start") == 0) {
            start_vehicle(&vehicles[i], speed);
        } else if (strcmp(cmd, "stop") == 0) {
            stop_vehicle(&vehicles[i]);
        } else if (strcmp(cmd, "move") == 0) {
            move_vehicle(&vehicles[i]);
        } else if (strcmp(cmd, "info") == 0) {
            display_vehicle_info(&vehicles[i]);
        } else if (strcmp(cmd, "quit") == 0) {
            printf("Exiting the simulation.\n");
            break;
        } else {
            printf("Unknown command.\n");
        }

        // Simulate movement every second
        for (int j = 0; j < vehicle_count; j++) {
            move_vehicle(&vehicles[j]);
        }

        sleep(1); // Introduce a delay of 1 second for simulation pacing
    }

    return 0;
}