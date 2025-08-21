//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct SpaceShip {
    int x;
    int y;
    int fuelTank;
};

int main() {
    srand(time(NULL)); // Initialize random seed

    struct SpaceShip ship = {0, 0, 100}; // Create a spaceship with starting position (0, 0) and fuel tank of 100
    int fuelCollected = 0;
    int obstacleCount = 0;

    // Main loop
    while (ship.fuelTank > 0) {
        // Move the spaceship randomly
        ship.x += rand() % 4 - 2;
        ship.y += rand() % 4 - 2;

        // Check for obstacles
        if (ship.x < 0 || ship.x > 100 || ship.y < 0 || ship.y > 100) {
            obstacleCount++;
            printf("Obstacle detected at (%d, %d).\n", ship.x, ship.y);
        }

        // Check if spaceship has collided with an obstacle
        if (obstacleCount > 0) {
            printf("Spaceship has collided with an obstacle!\n");
            break;
        }

        // Collect fuel resources
        if (rand() % 100 < 20) {
            fuelCollected += rand() % 10 + 1;
            printf("Fuel collected: %d\n", fuelCollected);
            ship.fuelTank += fuelCollected;
            fuelCollected = 0;
        }

        // Print spaceship position and fuel tank level
        printf("Spaceship position: (%d, %d)\n", ship.x, ship.y);
        printf("Fuel tank level: %d\n", ship.fuelTank);
    }

    return 0;
}