//Code Llama-13B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define VEHICLE_SPEED 10
#define VEHICLE_DIRECTION 90
#define VEHICLE_COORDINATES 100

struct vehicle {
    int speed;
    int direction;
    int coordinates[2];
};

struct vehicle create_vehicle(int speed, int direction) {
    struct vehicle v;
    v.speed = speed;
    v.direction = direction;
    v.coordinates[0] = 0;
    v.coordinates[1] = 0;
    return v;
}

void move_vehicle(struct vehicle *v) {
    switch (v->direction) {
        case 0:
            v->coordinates[1] += v->speed;
            break;
        case 90:
            v->coordinates[0] += v->speed;
            break;
        case 180:
            v->coordinates[1] -= v->speed;
            break;
        case 270:
            v->coordinates[0] -= v->speed;
            break;
    }
}

int main() {
    struct vehicle car = create_vehicle(VEHICLE_SPEED, VEHICLE_DIRECTION);
    for (int i = 0; i < VEHICLE_COORDINATES; i++) {
        move_vehicle(&car);
        printf("Vehicle coordinates: %d, %d\n", car.coordinates[0], car.coordinates[1]);
        sleep(1);
    }
    return 0;
}