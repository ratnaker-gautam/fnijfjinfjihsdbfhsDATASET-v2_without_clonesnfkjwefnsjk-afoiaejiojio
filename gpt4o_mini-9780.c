//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 50
#define MAX_VEHICLES 10

typedef struct {
    char name[30];
    float speed;
    float position;
    bool is_moving;
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];
int vehicle_count = 0;

void add_vehicle(const char *name, float speed) {
    if (vehicle_count < MAX_VEHICLES) {
        strncpy(vehicles[vehicle_count].name, name, sizeof(vehicles[vehicle_count].name) - 1);
        vehicles[vehicle_count].speed = speed;
        vehicles[vehicle_count].position = 0.0f;
        vehicles[vehicle_count].is_moving = false;
        vehicle_count++;
        printf("Vehicle '%s' added successfully!\n", name);
    } else {
        printf("Maximum vehicle limit reached. Cannot add more.\n");
    }
}

void start_vehicle(const char *name) {
    for (int i = 0; i < vehicle_count; i++) {
        if (strcmp(vehicles[i].name, name) == 0) {
            vehicles[i].is_moving = true;
            printf("Vehicle '%s' started moving at speed %.2f.\n", name, vehicles[i].speed);
            return;
        }
    }
    printf("Vehicle '%s' not found!\n", name);
}

void stop_vehicle(const char *name) {
    for (int i = 0; i < vehicle_count; i++) {
        if (strcmp(vehicles[i].name, name) == 0) {
            vehicles[i].is_moving = false;
            printf("Vehicle '%s' stopped.\n", name);
            return;
        }
    }
    printf("Vehicle '%s' not found!\n", name);
}

void update_positions() {
    for (int i = 0; i < vehicle_count; i++) {
        if (vehicles[i].is_moving) {
            vehicles[i].position += vehicles[i].speed;
        }
    }
}

void display_vehicles() {
    printf("\nCurrent Vehicle Status:\n");
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < vehicle_count; i++) {
        printf("Name: %s, Speed: %.2f, Position: %.2f, Moving: %s\n",
               vehicles[i].name, vehicles[i].speed, vehicles[i].position,
               vehicles[i].is_moving ? "Yes" : "No");
    }
    printf("----------------------------------------------------------\n");
}

int main() {
    char command[MAX_COMMAND_LENGTH];

    add_vehicle("Car1", 5.0);
    add_vehicle("Car2", 3.5);
    add_vehicle("Truck1", 2.0);

    while (true) {
        printf("\nEnter command (start/stop/display/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "display") == 0) {
            display_vehicles();
        } else {
            char vehicle_name[30];
            printf("Enter vehicle name: ");
            fgets(vehicle_name, sizeof(vehicle_name), stdin);
            vehicle_name[strcspn(vehicle_name, "\n")] = 0;

            if (strcmp(command, "start") == 0) {
                start_vehicle(vehicle_name);
            } else if (strcmp(command, "stop") == 0) {
                stop_vehicle(vehicle_name);
            } else {
                printf("Unknown command!\n");
            }
        }
        update_positions();
        sleep(1); // Simulate time passing
    }

    printf("Exiting simulation. Final vehicle positions:\n");
    display_vehicles();

    return 0;
}