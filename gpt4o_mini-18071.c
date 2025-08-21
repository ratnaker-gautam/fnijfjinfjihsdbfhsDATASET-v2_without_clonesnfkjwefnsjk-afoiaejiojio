//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define MAX_VEHICLES 10
#define MAX_NAME_LENGTH 20

typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP
} Direction;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Direction direction;
    int speed;
    int battery_life; // Percentage
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];
int vehicle_count = 0;

void setup_vehicle(int index, const char* name) {
    strncpy(vehicles[index].name, name, MAX_NAME_LENGTH);
    vehicles[index].direction = STOP;
    vehicles[index].speed = 0;
    vehicles[index].battery_life = 100;
    printf("Vehicle %s initialized.\n", vehicles[index].name);
}

void display_vehicles() {
    printf("\nCurrent Vehicles Status:\n");
    for (int i = 0; i < vehicle_count; i++) {
        printf("Name: %s | Direction: %d | Speed: %d | Battery Life: %d%%\n",
               vehicles[i].name, vehicles[i].direction, vehicles[i].speed, vehicles[i].battery_life);
    }
}

void control_vehicle(int index) {
    char command;
    
    printf("Controlling vehicle \"%s\". Use 'w' (forward), 's' (backward), 'a' (left), 'd' (right), 'x' (stop), 'q' (quit):\n",
           vehicles[index].name);
    
    while (1) {
        command = getchar();
        
        if (command == 'w') {
            vehicles[index].direction = FORWARD;
            vehicles[index].speed = 10;
        } else if (command == 's') {
            vehicles[index].direction = BACKWARD;
            vehicles[index].speed = 10;
        } else if (command == 'a') {
            vehicles[index].direction = LEFT;
            vehicles[index].speed = 5;
        } else if (command == 'd') {
            vehicles[index].direction = RIGHT;
            vehicles[index].speed = 5;
        } else if (command == 'x') {
            vehicles[index].direction = STOP;
            vehicles[index].speed = 0;
        } else if (command == 'q') {
            break;
        }
        
        vehicles[index].battery_life -= vehicles[index].speed * 0.01;
        if (vehicles[index].battery_life < 0) {
            vehicles[index].battery_life = 0;
            vehicles[index].speed = 0;
            vehicles[index].direction = STOP;
            printf("No battery left for vehicle \"%s\". Stopping...\n", vehicles[index].name);
            break;
        }
        
        printf("Vehicle \"%s\" is moving. Direction: %d, Speed: %d, Battery Life: %d%%\n",
               vehicles[index].name, vehicles[index].direction, vehicles[index].speed, vehicles[index].battery_life);
    }
}

int main() {
    vehicle_count = 3; // Change for more vehicles
    setup_vehicle(0, "RoboCar");
    setup_vehicle(1, "Buggy");
    setup_vehicle(2, "Drifter");

    while (1) {
        display_vehicles();
        
        int vehicle_index;
        printf("Select a vehicle to control (0-%d) or -1 to exit: ", vehicle_count - 1);
        scanf("%d", &vehicle_index);

        if (vehicle_index == -1) {
            printf("Exiting the simulation.\n");
            break;
        } else if (vehicle_index < 0 || vehicle_index >= vehicle_count) {
            printf("Invalid vehicle selection!\n");
            continue;
        }

        control_vehicle(vehicle_index);
    }

    printf("Simulation ended. Thank you for playing!\n");
    return 0;
}