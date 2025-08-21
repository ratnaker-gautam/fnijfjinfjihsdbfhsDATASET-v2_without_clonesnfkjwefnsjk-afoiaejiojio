//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_VEHICLES 10
#define NAME_LENGTH 30

typedef enum {
    STOP,
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT
} Direction;

typedef struct {
    char name[NAME_LENGTH];
    int id;
    Direction direction;
    int speed;
    int battery_level;
} RemoteControlVehicle;

void initializeVehicle(RemoteControlVehicle* vehicle, int id, const char* name) {
    vehicle->id = id;
    strncpy(vehicle->name, name, NAME_LENGTH);
    vehicle->direction = STOP;
    vehicle->speed = 0;
    vehicle->battery_level = 100; // Starts fully charged
}

void displayVehicleStatus(RemoteControlVehicle vehicle) {
    printf("Vehicle ID: %d\n", vehicle.id);
    printf("Name: %s\n", vehicle.name);
    printf("Direction: %d\n", vehicle.direction);
    printf("Speed: %d\n", vehicle.speed);
    printf("Battery Level: %d%%\n", vehicle.battery_level);
}

void moveVehicle(RemoteControlVehicle* vehicle, Direction dir, int speed) {
    if (vehicle->battery_level <= 0) {
        printf("Oh no! %s's battery is empty! Recharge it first.\n", vehicle->name);
        return;
    }
    vehicle->direction = dir;
    vehicle->speed = speed;
    vehicle->battery_level -= (speed / 10 + 1); // Simple battery drain formula
    if (vehicle->battery_level < 0) {
        vehicle->battery_level = 0;
    }
    printf("%s is moving ", vehicle->name);
    switch (dir) {
        case FORWARD: printf("FORWARD "); break;
        case BACKWARD: printf("BACKWARD "); break;
        case LEFT: printf("LEFT "); break;
        case RIGHT: printf("RIGHT "); break;
        default: printf("STOPPED "); break;
    }
    printf("at speed %d!\n", speed);
}

void rechargeVehicle(RemoteControlVehicle* vehicle) {
    printf("Recharging %s's battery...\n", vehicle->name);
    vehicle->battery_level = 100;
    printf("%s is fully recharged!\n", vehicle->name);
}

int main() {
    RemoteControlVehicle vehicles[MAX_VEHICLES];
    int vehicle_count = 0;

    // Initialize vehicles
    initializeVehicle(&vehicles[vehicle_count++], 1, "Speedster");
    initializeVehicle(&vehicles[vehicle_count++], 2, "Racer");
    initializeVehicle(&vehicles[vehicle_count++], 3, "Zoomer");

    char command[50];
    int vehicle_id, speed;
    
    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    
    while (1) {
        printf("\nEnter command (move <id> <direction> <speed>, recharge <id>, status <id>, quit): ");
        fgets(command, sizeof(command), stdin);
        
        char action[10];
        sscanf(command, "%s", action);
        
        if (strcmp(action, "quit") == 0) {
            printf("Thank you for playing! Goodbye!\n");
            break;
        } else if (strcmp(action, "status") == 0) {
            sscanf(command, "%*s %d", &vehicle_id);
            if (vehicle_id > 0 && vehicle_id <= vehicle_count) {
                displayVehicleStatus(vehicles[vehicle_id - 1]);
            } else {
                printf("Invalid vehicle ID!\n");
            }
        } else if (strcmp(action, "recharge") == 0) {
            sscanf(command, "%*s %d", &vehicle_id);
            if (vehicle_id > 0 && vehicle_id <= vehicle_count) {
                rechargeVehicle(&vehicles[vehicle_id - 1]);
            } else {
                printf("Invalid vehicle ID!\n");
            }
        } else if (strcmp(action, "move") == 0) {
            sscanf(command, "%*s %d %d %d", &vehicle_id, (int*)&speed, (int*)&speed);
            if (vehicle_id > 0 && vehicle_id <= vehicle_count) {
                moveVehicle(&vehicles[vehicle_id - 1], speed, speed);
            } else {
                printf("Invalid vehicle ID!\n");
            }
        } else {
            printf("Unknown command! Please try again.\n");
        }
        
        sleep(1); // Adding a little delay for better readability of output
    }

    return 0;
}