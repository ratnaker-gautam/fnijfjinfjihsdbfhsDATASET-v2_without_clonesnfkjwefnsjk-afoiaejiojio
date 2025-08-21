//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_VEHICLES 10
#define NAME_SIZE 30
#define MAX_COMMAND_SIZE 20

typedef struct {
    char name[NAME_SIZE];
    float speed; // in km/h
    float position; // in meters
    int is_moving; // 1 for moving, 0 for stopped
} RemoteControlVehicle;

void initialize_vehicle(RemoteControlVehicle *vehicle, const char* name) {
    strncpy(vehicle->name, name, NAME_SIZE);
    vehicle->speed = 0.0f;
    vehicle->position = 0.0f;
    vehicle->is_moving = 0;
}

void display_vehicle_info(RemoteControlVehicle *vehicle) {
    printf("Vehicle: %s\n", vehicle->name);
    printf("Speed: %.2f km/h\n", vehicle->speed);
    printf("Position: %.2f m\n", vehicle->position);
    printf("Status: %s\n", vehicle->is_moving ? "Moving" : "Stopped");
    printf("-----------------------\n");
}

void start_vehicle(RemoteControlVehicle *vehicle, float speed) {
    vehicle->speed = speed;
    vehicle->is_moving = 1;
    printf("%s started moving at %.2f km/h.\n", vehicle->name, speed);
}

void stop_vehicle(RemoteControlVehicle *vehicle) {
    vehicle->speed = 0.0f;
    vehicle->is_moving = 0;
    printf("%s has stopped.\n", vehicle->name);
}

void update_position(RemoteControlVehicle *vehicle, float time_interval) {
    if (vehicle->is_moving) {
        vehicle->position += (vehicle->speed * 1000 / 3600) * time_interval; // convert km/h to m/s
        printf("%s moved to position %.2f m.\n", vehicle->name, vehicle->position);
    }
}

void control_vehicle(RemoteControlVehicle *vehicle) {
    char command[MAX_COMMAND_SIZE];
    float speed, time_interval;

    while (1) {
        printf("Enter command for %s (start <speed>, stop, status, exit): ", vehicle->name);
        fgets(command, MAX_COMMAND_SIZE, stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove trailing newline

        if (strncmp(command, "start", 5) == 0) {
            sscanf(command + 6, "%f", &speed);
            start_vehicle(vehicle, speed);
        } else if (strncmp(command, "stop", 4) == 0) {
            stop_vehicle(vehicle);
        } else if (strncmp(command, "status", 6) == 0) {
            display_vehicle_info(vehicle);
        } else if (strncmp(command, "exit", 4) == 0) {
            printf("Exiting control for %s.\n", vehicle->name);
            break;
        } else {
            printf("Unknown command.\n");
        }

        if (vehicle->is_moving) {
            printf("Enter time interval (in seconds) for movement: ");
            scanf("%f", &time_interval);
            update_position(vehicle, time_interval);
            while(getchar() != '\n'); // Clear the newline from input buffer
        }
    }
}

int main() {
    RemoteControlVehicle vehicles[MAX_VEHICLES];
    int vehicle_count = 0;
    char vehicle_name[NAME_SIZE];

    printf("Welcome to the Remote Control Vehicle Simulator!\n");

    while (vehicle_count < MAX_VEHICLES) {
        printf("Enter vehicle name (or 'done' to finish): ");
        fgets(vehicle_name, NAME_SIZE, stdin);
        vehicle_name[strcspn(vehicle_name, "\n")] = '\0'; // Remove trailing newline

        if (strcmp(vehicle_name, "done") == 0)
            break;

        initialize_vehicle(&vehicles[vehicle_count], vehicle_name);
        vehicle_count++;
    }

    for (int i = 0; i < vehicle_count; ++i) {
        printf("\nControlling %s:\n", vehicles[i].name);
        control_vehicle(&vehicles[i]);
    }

    printf("Thank you for using the Remote Control Vehicle Simulator!\n");
    return 0;
}