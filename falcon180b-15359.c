//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the number of vehicles
#define NUM_VEHICLES 3

// Define the maximum speed of each vehicle
#define MAX_SPEED 10

// Define the maximum number of instructions each vehicle can receive
#define MAX_INSTRUCTIONS 100

// Define the structure for each vehicle
typedef struct {
    char name[20];
    int speed;
    int num_instructions;
    int instructions[MAX_INSTRUCTIONS];
} Vehicle;

// Define the array of vehicles
Vehicle vehicles[NUM_VEHICLES];

// Define the function prototypes
void initialize_vehicles();
void print_vehicle_status(int vehicle_index);
void execute_instructions(int vehicle_index);
void add_instruction(int vehicle_index, int instruction);

// Define the main function
int main() {
    initialize_vehicles();

    // Simulate the vehicles for 10 seconds
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < NUM_VEHICLES; j++) {
            execute_instructions(j);
        }
        printf("\n");
        for (int j = 0; j < NUM_VEHICLES; j++) {
            print_vehicle_status(j);
        }
        sleep(1);
    }

    return 0;
}

// Define the function to initialize the vehicles
void initialize_vehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        sprintf(vehicles[i].name, "Vehicle %d", i + 1);
        vehicles[i].speed = 0;
        vehicles[i].num_instructions = 0;
    }
}

// Define the function to print the status of a vehicle
void print_vehicle_status(int vehicle_index) {
    printf("%s: Speed = %d\n", vehicles[vehicle_index].name, vehicles[vehicle_index].speed);
}

// Define the function to execute the instructions for a vehicle
void execute_instructions(int vehicle_index) {
    for (int i = 0; i < vehicles[vehicle_index].num_instructions; i++) {
        switch (vehicles[vehicle_index].instructions[i]) {
            case 0:
                // Accelerate
                vehicles[vehicle_index].speed++;
                break;
            case 1:
                // Decelerate
                vehicles[vehicle_index].speed--;
                break;
            case 2:
                // Turn left
                vehicles[vehicle_index].speed -= 2;
                break;
            case 3:
                // Turn right
                vehicles[vehicle_index].speed += 2;
                break;
            default:
                break;
        }
    }
}

// Define the function to add an instruction to a vehicle
void add_instruction(int vehicle_index, int instruction) {
    if (vehicles[vehicle_index].num_instructions < MAX_INSTRUCTIONS) {
        vehicles[vehicle_index].instructions[vehicles[vehicle_index].num_instructions++] = instruction;
    }
}