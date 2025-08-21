//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_VEHICLES 10
#define COMMAND_LENGTH 50

typedef enum {
    STATUS_IDLE,
    STATUS_MOVING
} VehicleStatus;

typedef struct {
    char id[10];
    VehicleStatus status;
    float speed;
    float distance_traveled;
} RemoteControlVehicle;

RemoteControlVehicle vehicles[MAX_VEHICLES];
int vehicle_count = 0;

void initialize_vehicles() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        snprintf(vehicles[i].id, sizeof(vehicles[i].id), "RCV%d", i + 1);
        vehicles[i].status = STATUS_IDLE;
        vehicles[i].speed = 0.0;
        vehicles[i].distance_traveled = 0.0;
    }
    vehicle_count = MAX_VEHICLES;
}

void start_vehicle(RemoteControlVehicle *vehicle, float speed) {
    vehicle->speed = speed;
    vehicle->status = STATUS_MOVING;
    vehicle->distance_traveled = 0.0;
    printf("Vehicle %s started moving at speed: %.2f\n", vehicle->id, speed);
}

void stop_vehicle(RemoteControlVehicle *vehicle) {
    vehicle->status = STATUS_IDLE;
    vehicle->speed = 0.0;
    printf("Vehicle %s stopped.\n", vehicle->id);
}

void update_vehicle_status(RemoteControlVehicle *vehicle, float time_interval) {
    if (vehicle->status == STATUS_MOVING) {
        vehicle->distance_traveled += vehicle->speed * time_interval;
    }
}

void display_vehicle_status(RemoteControlVehicle *vehicle) {
    printf("Vehicle ID: %s\n", vehicle->id);
    printf("Status: %s\n", vehicle->status == STATUS_IDLE ? "Idle" : "Moving");
    printf("Current Speed: %.2f\n", vehicle->speed);
    printf("Distance Traveled: %.2f\n\n", vehicle->distance_traveled);
}

void parse_command(char *command) {
    char vehicle_id[10];
    float speed;
    
    if (strncmp(command, "START", 5) == 0) {
        sscanf(command, "START %s %f", vehicle_id, &speed);
        for (int i = 0; i < vehicle_count; i++) {
            if (strcmp(vehicles[i].id, vehicle_id) == 0) {
                start_vehicle(&vehicles[i], speed);
                return;
            }
        }
        printf("No vehicle found with ID: %s\n", vehicle_id);
    } else if (strncmp(command, "STOP", 4) == 0) {
        sscanf(command, "STOP %s", vehicle_id);
        for (int i = 0; i < vehicle_count; i++) {
            if (strcmp(vehicles[i].id, vehicle_id) == 0) {
                stop_vehicle(&vehicles[i]);
                return;
            }
        }
        printf("No vehicle found with ID: %s\n", vehicle_id);
    } else if (strncmp(command, "STATUS", 6) == 0) {
        sscanf(command, "STATUS %s", vehicle_id);
        for (int i = 0; i < vehicle_count; i++) {
            if (strcmp(vehicles[i].id, vehicle_id) == 0) {
                display_vehicle_status(&vehicles[i]);
                return;
            }
        }
        printf("No vehicle found with ID: %s\n", vehicle_id);
    } else {
        printf("Unknown command: %s\n", command);
    }
}

int main() {
    char command[COMMAND_LENGTH];
    float time_interval = 1.0;

    srand(time(NULL));
    initialize_vehicles();

    printf("Remote Control Vehicle Simulation\n");
    printf("Available Commands:\n");
    printf("1. START <VehicleID> <Speed>\n");
    printf("2. STOP <VehicleID>\n");
    printf("3. STATUS <VehicleID>\n");
    printf("4. EXIT\n");

    while (1) {
        printf("Enter command: ");
        fgets(command, COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "EXIT", 4) == 0) {
            break;
        }

        parse_command(command);

        // Simulate time passing and update vehicle status
        for (int i = 0; i < vehicle_count; i++) {
            update_vehicle_status(&vehicles[i], time_interval);
        }

        sleep((int)time_interval);
    }

    printf("Exiting the simulation. Goodbye!\n");
    return 0;
}