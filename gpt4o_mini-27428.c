//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>  // For usleep
#include <signal.h>  // For signal handling
#include <stdbool.h>

#define MAX_VEHICLES 10
#define COMMAND_LENGTH 20

typedef struct {
    int id;
    char name[20];
    int position;
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];
int vehicle_count = 0;
bool running = true;

void signal_handler(int signal) {
    running = false;
}

void create_vehicle(const char *name) {
    if (vehicle_count >= MAX_VEHICLES) {
        printf("Max vehicle limit reached.\n");
        return;
    }

    vehicles[vehicle_count].id = vehicle_count;
    strncpy(vehicles[vehicle_count].name, name, sizeof(vehicles[vehicle_count].name) - 1);
    vehicles[vehicle_count].position = 0;
    vehicle_count++;

    printf("Vehicle created: %s (ID: %d)\n", name, vehicle_count - 1);
}

void move_vehicle(int id, int distance) {
    if (id < 0 || id >= vehicle_count) {
        printf("Invalid vehicle ID: %d\n", id);
        return;
    }

    vehicles[id].position += distance;
    printf("Vehicle %s (ID: %d) moved to position %d.\n", vehicles[id].name, vehicles[id].id, vehicles[id].position);
}

void display_vehicles() {
    if (vehicle_count == 0) {
        printf("No vehicles available.\n");
        return;
    }

    printf("\nCurrent vehicles:\n");
    for (int i = 0; i < vehicle_count; i++) {
        printf("ID: %d, Name: %s, Position: %d\n", vehicles[i].id, vehicles[i].name, vehicles[i].position);
    }
    printf("\n");
}

void simulate_commands() {
    char command[COMMAND_LENGTH];
    int id, distance;

    while (running) {
        printf("Enter command (create <name>, move <id> <distance>, display, exit): ");
        fgets(command, COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0;  // Remove trailing newline

        if (strncmp(command, "create ", 7) == 0) {
            create_vehicle(command + 7);
        } else if (strncmp(command, "move ", 5) == 0) {
            sscanf(command + 5, "%d %d", &id, &distance);
            move_vehicle(id, distance);
        } else if (strcmp(command, "display") == 0) {
            display_vehicles();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting simulation.\n");
            running = false;
        } else {
            printf("Unknown command.\n");
        }
    }
}

int main() {
    signal(SIGINT, signal_handler);
    printf("Remote Control Vehicle Simulation\n");

    while (running) {
        simulate_commands();
        usleep(100000);  // Sleep for 0.1 seconds to reduce CPU usage
    }

    printf("Simulation ended.\n");
    return 0;
}