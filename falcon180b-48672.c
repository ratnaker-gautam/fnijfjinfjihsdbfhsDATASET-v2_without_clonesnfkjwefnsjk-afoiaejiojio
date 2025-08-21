//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the speed of the vehicle
#define SPEED 5

// Define the direction keys
#define UP 72
#define DOWN 80
#define LEFT 75
#define RIGHT 77

// Define the width and height of the screen
#define WIDTH 80
#define HEIGHT 25

// Define the structure of the vehicle
typedef struct {
    char symbol;
    int x, y;
} Vehicle;

// Initialize the vehicle
void init_vehicle(Vehicle *vehicle) {
    vehicle->symbol = '@';
    vehicle->x = (WIDTH - 1) / 2;
    vehicle->y = (HEIGHT - 1) / 2;
}

// Move the vehicle
void move_vehicle(Vehicle *vehicle, int direction) {
    switch (direction) {
        case UP:
            if (vehicle->y > 0 && getchar()!= '\n') {
                vehicle->y--;
            }
            break;
        case DOWN:
            if (vehicle->y < HEIGHT - 1 && getchar()!= '\n') {
                vehicle->y++;
            }
            break;
        case LEFT:
            if (vehicle->x > 0 && getchar()!= '\n') {
                vehicle->x--;
            }
            break;
        case RIGHT:
            if (vehicle->x < WIDTH - 1 && getchar()!= '\n') {
                vehicle->x++;
            }
            break;
        default:
            break;
    }
}

// Draw the vehicle
void draw_vehicle(Vehicle vehicle) {
    printf("%c", vehicle.symbol);
}

// Erase the vehicle
void erase_vehicle(Vehicle vehicle) {
    printf(" ");
}

// Main function
int main() {
    srand(time(NULL));

    // Initialize the vehicle
    Vehicle vehicle;
    init_vehicle(&vehicle);

    // Loop until the user presses ESC
    while (1) {
        // Clear the screen
        system("clear");

        // Draw the road
        for (int i = 0; i < WIDTH; i++) {
            printf("_");
        }
        printf("\n");

        // Draw the vehicle
        draw_vehicle(vehicle);

        // Get the user input
        int direction = getchar();

        // Move the vehicle
        move_vehicle(&vehicle, direction);

        // Erase the vehicle
        erase_vehicle(vehicle);

        // Check if the user wants to quit
        if (direction == 27) {
            break;
        }

        // Delay the program
        usleep(100000);
    }

    return 0;
}