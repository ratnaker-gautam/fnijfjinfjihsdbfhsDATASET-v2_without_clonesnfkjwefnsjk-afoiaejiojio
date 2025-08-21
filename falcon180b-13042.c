//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 50
#define SPEED 5

// Define the vehicle structure
typedef struct {
    int x, y;
    int direction;
} vehicle_t;

// Initialize the vehicle
void init_vehicle(vehicle_t* vehicle) {
    vehicle->x = 0;
    vehicle->y = 0;
    vehicle->direction = 0;
}

// Move the vehicle
void move_vehicle(vehicle_t* vehicle) {
    switch (vehicle->direction) {
        case 0:
            vehicle->y += SPEED;
            break;
        case 1:
            vehicle->x += SPEED;
            break;
        case 2:
            vehicle->y -= SPEED;
            break;
        case 3:
            vehicle->x -= SPEED;
            break;
    }
}

// Draw the vehicle
void draw_vehicle(vehicle_t* vehicle) {
    printf("Vehicle: ");
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (i == vehicle->x && j == vehicle->y) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    srand(time(NULL));

    // Initialize the vehicle
    vehicle_t vehicle;
    init_vehicle(&vehicle);

    // Draw the initial state of the vehicle
    draw_vehicle(&vehicle);

    // Main loop
    while (1) {
        // Get user input
        int input = rand() % 4;

        // Move the vehicle
        move_vehicle(&vehicle);

        // Draw the updated state of the vehicle
        draw_vehicle(&vehicle);

        // Wait for a random amount of time
        int wait_time = rand() % 5 + 1;
        sleep(wait_time);
    }

    return 0;
}