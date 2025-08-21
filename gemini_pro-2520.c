//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define LEFT 0
#define RIGHT 1
#define FORWARD 2
#define BACKWARD 3

typedef struct {
    int16_t x;
    int16_t y;
    int8_t direction;
} Vehicle;

void move_vehicle(Vehicle *vehicle, int8_t direction) {
    switch (direction) {
        case LEFT:
            vehicle->x--;
            break;
        case RIGHT:
            vehicle->x++;
            break;
        case FORWARD:
            vehicle->y++;
            break;
        case BACKWARD:
            vehicle->y--;
            break;
    }
}

int main() {
    Vehicle vehicle = {0, 0, FORWARD};

    // Get input from user
    printf("Enter a series of commands (L/R/F/B) or 'q' to quit: ");
    char command;
    while ((command = getchar()) != 'q') {
        switch (command) {
            case 'L':
                move_vehicle(&vehicle, LEFT);
                break;
            case 'R':
                move_vehicle(&vehicle, RIGHT);
                break;
            case 'F':
                move_vehicle(&vehicle, FORWARD);
                break;
            case 'B':
                move_vehicle(&vehicle, BACKWARD);
                break;
        }
    }

    // Print the final position of the vehicle
    printf("Final position: (%d, %d)\n", vehicle.x, vehicle.y);

    return 0;
}