//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_VEHICLES 10
#define NAME_LENGTH 20

typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP
} Direction;

typedef struct {
    char name[NAME_LENGTH];
    int x; // X position
    int y; // Y position
    Direction direction;
} Vehicle;

void initializeVehicle(Vehicle *v, const char *name) {
    strncpy(v->name, name, NAME_LENGTH);
    v->x = 0;
    v->y = 0;
    v->direction = STOP;
}

void printVehiclePosition(const Vehicle *v) {
    printf("%s is at (%d, %d) facing ", v->name, v->x, v->y);
    switch (v->direction) {
        case FORWARD: printf("FORWARD\n"); break;
        case BACKWARD: printf("BACKWARD\n"); break;
        case LEFT: printf("LEFT\n"); break;
        case RIGHT: printf("RIGHT\n"); break;
        case STOP: printf("STOPPED\n"); break;
    }
}

void moveVehicle(Vehicle *v, Direction d) {
    v->direction = d;
    switch (d) {
        case FORWARD: v->y += 1; break;
        case BACKWARD: v->y -= 1; break;
        case LEFT: v->x -= 1; break;
        case RIGHT: v->x += 1; break;
        case STOP: break;
    }
}

void printMenu() {
    printf("\nRemote Control Vehicle Simulator\n");
    printf("1. Move FORWARD\n");
    printf("2. Move BACKWARD\n");
    printf("3. Turn LEFT\n");
    printf("4. Turn RIGHT\n");
    printf("5. STOP\n");
    printf("6. Show Vehicle Positions\n");
    printf("7. Exit\n");
    printf("Choose an option: ");
}

int main() {
    Vehicle vehicles[MAX_VEHICLES];
    int vehicleCount = 0;

    // Simulate the creation of vehicles
    initializeVehicle(&vehicles[vehicleCount++], "Car");
    initializeVehicle(&vehicles[vehicleCount++], "Truck");
    initializeVehicle(&vehicles[vehicleCount++], "Bike");
    
    int choice;
    while (1) {
        printMenu();
        scanf("%d", &choice);

        if (choice == 7) {
            printf("Exiting the simulator.\n");
            break;
        }

        for (int i = 0; i < vehicleCount; ++i) {
            switch (choice) {
                case 1: moveVehicle(&vehicles[i], FORWARD); break;
                case 2: moveVehicle(&vehicles[i], BACKWARD); break;
                case 3: moveVehicle(&vehicles[i], LEFT); break;
                case 4: moveVehicle(&vehicles[i], RIGHT); break;
                case 5: moveVehicle(&vehicles[i], STOP); break;
                case 6: printVehiclePosition(&vehicles[i]); break;
                default: printf("Invalid option. Please try again.\n");
            }
        }

        usleep(500000); // Sleep for 0.5 seconds
    }

    return 0;
}