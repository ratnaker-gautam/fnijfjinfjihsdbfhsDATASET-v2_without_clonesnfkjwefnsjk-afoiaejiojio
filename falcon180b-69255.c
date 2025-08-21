//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 100
#define MIN_SPEED 0
#define MAX_TURN_RADIUS 100
#define MIN_TURN_RADIUS 0

typedef struct {
    int speed;
    int turn_radius;
} Vehicle;

void init_vehicle(Vehicle* v) {
    v->speed = MAX_SPEED;
    v->turn_radius = MIN_TURN_RADIUS;
}

void move_vehicle(Vehicle* v, int direction) {
    if (direction == 0) {
        // Forward
        v->speed += 10;
    } else {
        // Backward
        v->speed -= 10;
    }
}

void turn_vehicle(Vehicle* v, int direction) {
    if (direction == 0) {
        // Left
        v->turn_radius -= 10;
    } else {
        // Right
        v->turn_radius += 10;
    }
}

int main() {
    srand(time(NULL));
    Vehicle vehicle;
    init_vehicle(&vehicle);
    int direction = rand() % 2;

    while (1) {
        int speed = rand() % MAX_SPEED;
        int turn_radius = rand() % MAX_TURN_RADIUS;
        move_vehicle(&vehicle, direction);
        turn_vehicle(&vehicle, rand() % 2);

        if (vehicle.speed > MAX_SPEED) {
            vehicle.speed = MAX_SPEED;
        } else if (vehicle.speed < MIN_SPEED) {
            vehicle.speed = MIN_SPEED;
        }

        if (vehicle.turn_radius > MAX_TURN_RADIUS) {
            vehicle.turn_radius = MAX_TURN_RADIUS;
        } else if (vehicle.turn_radius < MIN_TURN_RADIUS) {
            vehicle.turn_radius = MIN_TURN_RADIUS;
        }

        printf("Speed: %d\n", vehicle.speed);
        printf("Turn radius: %d\n", vehicle.turn_radius);
        printf("Direction: %s\n", direction == 0? "Forward" : "Backward");
        printf("Turning direction: %s\n", turn_radius > 0? "Left" : "Right");
        printf("\n");

        usleep(100000);
    }

    return 0;
}