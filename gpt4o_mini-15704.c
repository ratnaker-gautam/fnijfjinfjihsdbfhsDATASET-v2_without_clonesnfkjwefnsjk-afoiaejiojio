//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define MAX_VEHICLES 5
#define COMMAND_LENGTH 20

typedef struct {
    char name[30];
    int position;
    int speed;
    int direction; // 1: Forward, 0: Stop, -1: Backward
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];
int vehicle_count = 0;

// Function prototypes
void init_vehicles();
void display_vehicles();
void control_vehicle(int vehicle_index, const char* command);
int getch(); // To read a single character without pressing enter

int main() {
    init_vehicles();
    char command[COMMAND_LENGTH];
    
    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    display_vehicles();
    
    while (1) {
        printf("\nEnter vehicle index (0-%d) followed by command (start, stop, forward, backward, status) or 'quit' to exit:\n", vehicle_count - 1);
        fgets(command, COMMAND_LENGTH, stdin);
        
        if (strncmp(command, "quit", 4) == 0) {
            break;
        }

        int vehicle_index;
        char vehicle_command[COMMAND_LENGTH];
        
        sscanf(command, "%d %s", &vehicle_index, vehicle_command);
        
        if (vehicle_index < 0 || vehicle_index >= vehicle_count) {
            printf("Invalid vehicle index!\n");
            continue;
        }
        
        control_vehicle(vehicle_index, vehicle_command);
    }
    
    printf("Exiting the simulation. Goodbye!\n");
    return 0;
}

void init_vehicles() {
    strcpy(vehicles[0].name, "Rover");
    vehicles[0].position = 0;
    vehicles[0].speed = 0;
    vehicles[0].direction = 0;

    strcpy(vehicles[1].name, "Rocket");
    vehicles[1].position = 0;
    vehicles[1].speed = 0;
    vehicles[1].direction = 0;

    strcpy(vehicles[2].name, "Charger");
    vehicles[2].position = 0;
    vehicles[2].speed = 0;
    vehicles[2].direction = 0;

    strcpy(vehicles[3].name, "Explorer");
    vehicles[3].position = 0;
    vehicles[3].speed = 0;
    vehicles[3].direction = 0;

    strcpy(vehicles[4].name, "Phantom");
    vehicles[4].position = 0;
    vehicles[4].speed = 0;
    vehicles[4].direction = 0;

    vehicle_count = 5;
}

void display_vehicles() {
    for (int i = 0; i < vehicle_count; i++) {
        printf("Vehicle %d: %s - Position: %d, Speed: %d, Direction: %d\n", 
               i, vehicles[i].name, vehicles[i].position, vehicles[i].speed, vehicles[i].direction);
    }
}

void control_vehicle(int vehicle_index, const char* command) {
    Vehicle* vehicle = &vehicles[vehicle_index];

    if (strcmp(command, "start") == 0) {
        vehicle->direction = 1;
        vehicle->speed = 10;
        printf("%s started!\n", vehicle->name);
    } 
    else if (strcmp(command, "stop") == 0) {
        vehicle->direction = 0;
        vehicle->speed = 0;
        printf("%s stopped!\n", vehicle->name);
    } 
    else if (strcmp(command, "forward") == 0) {
        vehicle->direction = 1;
        vehicle->position += vehicle->speed;
        printf("%s moving forward! Position: %d\n", vehicle->name, vehicle->position);
    } 
    else if (strcmp(command, "backward") == 0) {
        vehicle->direction = -1;
        vehicle->position -= vehicle->speed;
        printf("%s moving backward! Position: %d\n", vehicle->name, vehicle->position);
    } 
    else if (strcmp(command, "status") == 0) {
        printf("%s status: Position: %d, Speed: %d, Direction: %d\n", 
               vehicle->name, vehicle->position, vehicle->speed, vehicle->direction);
    } 
    else {
        printf("Invalid command!\n");
    }
}