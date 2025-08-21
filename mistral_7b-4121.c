//MISTRAL-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define MAX_FUEL 100
#define MAX_SHIELDS 50

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    int fuelLevel;
    int shieldLevel;
} Spaceship;

void initSpaceship(Spaceship *ship) {
    ship->x = 0.0;
    ship->y = 0.0;
    ship->z = 0.0;
    ship->vx = 0.0;
    ship->vy = 0.0;
    ship->vz = 0.0;
    ship->ax = 0.0;
    ship->ay = 0.0;
    ship->az = 0.0;
    ship->fuelLevel = MAX_FUEL;
    ship->shieldLevel = MAX_SHIELDS;
}

void applyAcceleration(Spaceship *ship, double ax, double ay, double az) {
    ship->ax = ax;
    ship->ay = ay;
    ship->az = az;
}

void displaySpaceship(const Spaceship *ship) {
    printf("Position: (%.2f, %.2f, %.2f)\n", ship->x, ship->y, ship->z);
    printf("Velocity: (%.2f, %.2f, %.2f)\n", ship->vx, ship->vy, ship->vz);
    printf("Acceleration: (%.2f, %.2f, %.2f)\n", ship->ax, ship->ay, ship->az);
    printf("Fuel level: %d\n", ship->fuelLevel);
    printf("Shield level: %d\n", ship->shieldLevel);
}

int main() {
    Spaceship myShip;

    initSpaceship(&myShip);

    printf("Initial spaceship status:\n");
    displaySpaceship(&myShip);

    applyAcceleration(&myShip, 1.0, 0.0, 0.0);

    printf("\nAfter applying acceleration:\n");
    displaySpaceship(&myShip);

    return 0;
}