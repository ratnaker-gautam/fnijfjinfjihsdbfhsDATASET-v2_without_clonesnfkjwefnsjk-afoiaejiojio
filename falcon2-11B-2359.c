//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int z;
} Point;

typedef struct {
    Point pos;
    Point vel;
    Point acc;
} Car;

Car car;

int main() {
    srand(time(NULL));

    car.pos.x = 0;
    car.pos.y = 0;
    car.pos.z = 0;

    car.vel.x = 0;
    car.vel.y = 0;
    car.vel.z = 0;

    car.acc.x = 0;
    car.acc.y = 0;
    car.acc.z = 0;

    while (1) {
        printf("X: %d Y: %d Z: %d\n", car.pos.x, car.pos.y, car.pos.z);
        printf("VX: %d VY: %d VZ: %d\n", car.vel.x, car.vel.y, car.vel.z);
        printf("AX: %d AY: %d AZ: %d\n", car.acc.x, car.acc.y, car.acc.z);

        // Simulate car movement
        car.pos.x += car.vel.x;
        car.pos.y += car.vel.y;
        car.pos.z += car.vel.z;

        car.vel.x += car.acc.x;
        car.vel.y += car.acc.y;
        car.vel.z += car.acc.z;

        // Add random noise to the acceleration
        car.acc.x += (rand() % 10) - 5;
        car.acc.y += (rand() % 10) - 5;
        car.acc.z += (rand() % 10) - 5;

        // Limit acceleration values
        if (car.acc.x > 10) {
            car.acc.x = 10;
        }
        if (car.acc.y > 10) {
            car.acc.y = 10;
        }
        if (car.acc.z > 10) {
            car.acc.z = 10;
        }

        if (car.vel.x > 10) {
            car.vel.x = 10;
        }
        if (car.vel.y > 10) {
            car.vel.y = 10;
        }
        if (car.vel.z > 10) {
            car.vel.z = 10;
        }
    }

    return 0;
}