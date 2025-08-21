//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SPEED 5
#define TURN_RATE 0.1
#define SENSOR_RANGE 20

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    Point direction;
    int speed;
} Vehicle;

void move(Vehicle *vehicle, int dx, int dy) {
    vehicle->position.x += dx * SPEED;
    vehicle->position.y += dy * SPEED;
}

void turn(Vehicle *vehicle, int angle) {
    vehicle->direction.x += angle * TURN_RATE;
    vehicle->direction.y += angle * TURN_RATE;
}

int sense(Vehicle *vehicle, Point target) {
    int distance = sqrt(pow(vehicle->position.x - target.x, 2) + pow(vehicle->position.y - target.y, 2));
    return distance <= SENSOR_RANGE;
}

void main() {
    srand(time(NULL));

    Vehicle vehicle;
    vehicle.position.x = rand() % 100;
    vehicle.position.y = rand() % 100;
    vehicle.direction.x = 1;
    vehicle.direction.y = 0;
    vehicle.speed = SPEED;

    Point target;
    target.x = rand() % 100;
    target.y = rand() % 100;

    while (1) {
        if (sense(&vehicle, target)) {
            printf("Target found!\n");
            break;
        }

        int dx = 0;
        int dy = 0;

        if (sense(&vehicle, (Point) {vehicle.position.x + dx, vehicle.position.y + dy})) {
            move(&vehicle, dx, dy);
        } else {
            turn(&vehicle, 1);
        }
    }
}