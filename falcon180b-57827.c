//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Define the number of directions the vehicle can move
#define NUM_DIRECTIONS 4

// Define the structure of the vehicle
typedef struct {
    int x;
    int y;
    int direction;
} Vehicle;

// Function to move the vehicle in the given direction
void move(Vehicle *vehicle, int direction) {
    switch(direction) {
        case 0: // Up
            vehicle->y -= 1;
            break;
        case 1: // Down
            vehicle->y += 1;
            break;
        case 2: // Left
            vehicle->x -= 1;
            break;
        case 3: // Right
            vehicle->x += 1;
            break;
    }
}

// Function to print the current position of the vehicle
void print_position(Vehicle vehicle) {
    printf("Current position: (%d, %d)\n", vehicle.x, vehicle.y);
}

// Function to simulate the movement of the vehicle
void simulate_movement(Vehicle *vehicle, int num_moves, int *move_sequence) {
    for(int i = 0; i < num_moves; i++) {
        move(vehicle, move_sequence[i]);
        print_position(*vehicle);
    }
}

// Function to generate a random move sequence
void generate_move_sequence(int *move_sequence, int num_moves) {
    for(int i = 0; i < num_moves; i++) {
        move_sequence[i] = rand() % NUM_DIRECTIONS;
    }
}

// Main function
int main() {
    Vehicle vehicle;
    vehicle.x = 0;
    vehicle.y = 0;
    vehicle.direction = 0;

    // Generate a random move sequence
    int move_sequence[10];
    generate_move_sequence(move_sequence, 10);

    // Simulate the movement of the vehicle
    simulate_movement(&vehicle, 10, move_sequence);

    return 0;
}