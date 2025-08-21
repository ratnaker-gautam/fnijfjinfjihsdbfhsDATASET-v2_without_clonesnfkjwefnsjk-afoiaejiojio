//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_VEHICLES 5
#define MAX_COMMAND_LENGTH 10

typedef enum { IDLE, MOVING_FORWARD, MOVING_BACKWARD, TURNING_LEFT, TURNING_RIGHT } VehicleState;

typedef struct {
    int id;
    VehicleState state;
    int position_x;
    int position_y;
} RemoteControlVehicle;

RemoteControlVehicle vehicles[MAX_VEHICLES];
int vehicle_count = 0;

void initialize_vehicles() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].state = IDLE;
        vehicles[i].position_x = 0;
        vehicles[i].position_y = 0;
    }
}

void update_vehicle_position(RemoteControlVehicle *vehicle) {
    switch (vehicle->state) {
        case MOVING_FORWARD:
            vehicle->position_y += 1;
            break;
        case MOVING_BACKWARD:
            vehicle->position_y -= 1;
            break;
        case TURNING_LEFT:
            vehicle->position_x -= 1;
            break;
        case TURNING_RIGHT:
            vehicle->position_x += 1;
            break;
        case IDLE:
        default:
            break;
    }
}

void print_vehicle_status(RemoteControlVehicle *vehicle) {
    printf("Vehicle ID: %d\n", vehicle->id);
    printf("Current Position: (%d, %d)\n", vehicle->position_x, vehicle->position_y);
    printf("Current State: ");
    switch (vehicle->state) {
        case IDLE: printf("Idle\n"); break;
        case MOVING_FORWARD: printf("Moving Forward\n"); break;
        case MOVING_BACKWARD: printf("Moving Backward\n"); break;
        case TURNING_LEFT: printf("Turning Left\n"); break;
        case TURNING_RIGHT: printf("Turning Right\n"); break;
    }
    printf("-------------------------\n");
}

void execute_command(RemoteControlVehicle *vehicle, const char *command) {
    if (strcmp(command, "start") == 0) {
        vehicle->state = MOVING_FORWARD;
    } else if (strcmp(command, "stop") == 0) {
        vehicle->state = IDLE;
    } else if (strcmp(command, "back") == 0) {
        vehicle->state = MOVING_BACKWARD;
    } else if (strcmp(command, "left") == 0) {
        vehicle->state = TURNING_LEFT;
    } else if (strcmp(command, "right") == 0) {
        vehicle->state = TURNING_RIGHT;
    } else {
        printf("Unknown command: %s\n", command);
    }
}

void simulate_vehicle(RemoteControlVehicle *vehicle) {
    for (int i = 0; i < 5; i++) {
        update_vehicle_position(vehicle);
        print_vehicle_status(vehicle);
        sleep(1);
    }
}

int main() {
    char command[MAX_COMMAND_LENGTH];
    initialize_vehicles();

    while (1) {
        printf("Enter command for Vehicle ID (1-%d) or 'exit' to quit: ", MAX_VEHICLES);
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "exit") == 0) {
            break;
        }

        int vehicle_id = atoi(command);
        if (vehicle_id < 1 || vehicle_id > MAX_VEHICLES) {
            printf("Invalid Vehicle ID. Please try again.\n");
            continue;
        }

        printf("Enter command for Vehicle ID %d (start, stop, back, left, right): ", vehicle_id);
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0;

        execute_command(&vehicles[vehicle_id - 1], command);
        simulate_vehicle(&vehicles[vehicle_id - 1]);
    }

    printf("Exiting simulation.\n");
    return 0;
}