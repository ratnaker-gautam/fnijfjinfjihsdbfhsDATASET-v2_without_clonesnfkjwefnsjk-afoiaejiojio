//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int z;
} Point;

typedef struct {
    int floor;
    int direction;
    Point location;
    int speed;
} Elevator;

int main() {
    // Create elevator and set its initial position
    Elevator elevator = {0, 0, 0, 0};

    // Set elevator's starting floor
    elevator.floor = 0;

    // Set elevator's starting direction
    elevator.direction = 0;

    // Set elevator's starting position
    elevator.location.x = 0;
    elevator.location.y = 0;
    elevator.location.z = 0;

    // Set elevator's starting speed
    elevator.speed = 0;

    // Print initial elevator position
    printf("Initial position: (%d, %d, %d)\n", elevator.location.x, elevator.location.y, elevator.location.z);

    int t = 0;
    while (1) {
        // Calculate elevator's movement
        switch (elevator.direction) {
            case 0:
                elevator.location.x += elevator.speed;
                elevator.location.y += elevator.speed;
                elevator.location.z += elevator.speed;
                break;
            case 1:
                elevator.location.x -= elevator.speed;
                elevator.location.y += elevator.speed;
                elevator.location.z += elevator.speed;
                break;
            case 2:
                elevator.location.x += elevator.speed;
                elevator.location.y -= elevator.speed;
                elevator.location.z += elevator.speed;
                break;
            case 3:
                elevator.location.x -= elevator.speed;
                elevator.location.y -= elevator.speed;
                elevator.location.z += elevator.speed;
                break;
            case 4:
                elevator.location.x += elevator.speed;
                elevator.location.y -= elevator.speed;
                elevator.location.z -= elevator.speed;
                break;
            case 5:
                elevator.location.x -= elevator.speed;
                elevator.location.y += elevator.speed;
                elevator.location.z -= elevator.speed;
                break;
            case 6:
                elevator.location.x -= elevator.speed;
                elevator.location.y -= elevator.speed;
                elevator.location.z -= elevator.speed;
                break;
            case 7:
                elevator.location.x += elevator.speed;
                elevator.location.y += elevator.speed;
                elevator.location.z -= elevator.speed;
                break;
        }

        // Check if elevator has reached its destination
        if (elevator.floor == elevator.location.z) {
            printf("Elevator has reached its destination\n");
            break;
        }

        // Print elevator's current position
        printf("Current position: (%d, %d, %d)\n", elevator.location.x, elevator.location.y, elevator.location.z);

        // Update elevator's direction
        elevator.direction = (elevator.direction + 1) % 8;

        // Wait for a short period of time
        sleep(1);

        // Increment time
        t++;
    }

    return 0;
}