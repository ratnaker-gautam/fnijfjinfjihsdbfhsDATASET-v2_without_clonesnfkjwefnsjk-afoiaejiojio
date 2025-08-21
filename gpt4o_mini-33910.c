//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>

#define MAX_VEHICLES 5
#define COMMAND_LENGTH 20

typedef enum {
    STOPPED,
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT
} VehicleState;

typedef struct {
    char name[20];
    VehicleState state;
    int speed;
} Vehicle;

void initialize_vehicle(Vehicle *vehicle, const char *name) {
    strncpy(vehicle->name, name, sizeof(vehicle->name) - 1);
    vehicle->name[sizeof(vehicle->name) - 1] = '\0';
    vehicle->state = STOPPED;
    vehicle->speed = 0;
}

void print_vehicle_status(const Vehicle *vehicle) {
    printf("Vehicle: %s, State: %d, Speed: %d\n", vehicle->name, vehicle->state, vehicle->speed);
}

void start_vehicle(Vehicle *vehicle, int speed) {
    if (speed < 0 || speed > 100) {
        printf("Speed should be between 0 and 100.\n");
        return;
    }
    vehicle->speed = speed;
    vehicle->state = FORWARD;
    printf("%s is now moving forward at speed %d\n", vehicle->name, speed);
}

void stop_vehicle(Vehicle *vehicle) {
    vehicle->state = STOPPED;
    vehicle->speed = 0;
    printf("%s has stopped.\n", vehicle->name);
}

void change_direction(Vehicle *vehicle, VehicleState direction) {
    if (vehicle->state != STOPPED) {
        vehicle->state = direction;
        const char *direction_str;
        switch (direction) {
            case LEFT: direction_str = "left"; break;
            case RIGHT: direction_str = "right"; break;
            case BACKWARD: direction_str = "backward"; break;
            default: direction_str = "unknown"; break;
        }
        printf("%s is now moving %s.\n", vehicle->name, direction_str);
    } else {
        printf("%s is stopped. Cannot change direction!\n", vehicle->name);
    }
}

void manage_vehicles(Vehicle *vehicles, int vehicle_count) {
    char command[COMMAND_LENGTH];
    while (true) {
        printf("Enter command (start, stop, forward, backward, left, right, status, exit): ");
        scanf("%s", command);

        if (strcmp(command, "exit") == 0) {
            break;
        }

        if (strcmp(command, "status") == 0) {
            for (int i = 0; i < vehicle_count; i++) {
                print_vehicle_status(&vehicles[i]);
            }
            continue;
        }

        char vehicle_name[20];
        int speed = 0;
        printf("Enter vehicle name: ");
        scanf("%s", vehicle_name);

        Vehicle *vehicle = NULL;
        for (int i = 0; i < vehicle_count; i++) {
            if (strcmp(vehicles[i].name, vehicle_name) == 0) {
                vehicle = &vehicles[i];
                break;
            }
        }

        if (!vehicle) {
            printf("Vehicle not found.\n");
            continue;
        }

        if (strcmp(command, "start") == 0) {
            printf("Enter speed (0-100): ");
            scanf("%d", &speed);
            start_vehicle(vehicle, speed);
        } else if (strcmp(command, "stop") == 0) {
            stop_vehicle(vehicle);
        } else if (strcmp(command, "forward") == 0) {
            change_direction(vehicle, FORWARD);
        } else if (strcmp(command, "backward") == 0) {
            change_direction(vehicle, BACKWARD);
        } else if (strcmp(command, "left") == 0) {
            change_direction(vehicle, LEFT);
        } else if (strcmp(command, "right") == 0) {
            change_direction(vehicle, RIGHT);
        } else {
            printf("Unknown command.\n");
        }
    }
}

int main() {
    Vehicle vehicles[MAX_VEHICLES];
    initialize_vehicle(&vehicles[0], "Car");
    initialize_vehicle(&vehicles[1], "Truck");
    initialize_vehicle(&vehicles[2], "Boat");
    initialize_vehicle(&vehicles[3], "Helicopter");
    initialize_vehicle(&vehicles[4], "Drone");

    printf("Welcome to the Remote Control Vehicle Simulator!\n");
    manage_vehicles(vehicles, MAX_VEHICLES);

    printf("Exiting the simulator. Goodbye!\n");
    return 0;
}