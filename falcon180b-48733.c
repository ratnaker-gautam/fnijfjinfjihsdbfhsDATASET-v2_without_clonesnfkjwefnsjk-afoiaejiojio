//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MIN_SPEED 1
#define TURN_ANGLE 10
#define MOVE_DISTANCE 10

typedef struct {
    int x, y;
    int speed;
    int direction;
} Vehicle;

void init_vehicle(Vehicle *vehicle) {
    vehicle->x = 0;
    vehicle->y = 0;
    vehicle->speed = MIN_SPEED;
    vehicle->direction = 0;
}

void move_vehicle(Vehicle *vehicle, int speed, int direction) {
    vehicle->speed = speed;
    vehicle->direction = direction;
}

void turn_vehicle(Vehicle *vehicle, int angle) {
    vehicle->direction += angle;
}

void drive_vehicle(Vehicle *vehicle) {
    int dx = 0;
    int dy = 0;

    if (vehicle->direction == 0) {
        dx = vehicle->speed;
    } else if (vehicle->direction == 90) {
        dy = vehicle->speed;
    } else if (vehicle->direction == 180) {
        dx = -vehicle->speed;
    } else if (vehicle->direction == 270) {
        dy = -vehicle->speed;
    }

    vehicle->x += dx;
    vehicle->y += dy;
}

void display_vehicle(Vehicle *vehicle) {
    printf("Vehicle at (%d, %d)\n", vehicle->x, vehicle->y);
}

int main() {
    srand(time(NULL));

    Vehicle vehicle;
    init_vehicle(&vehicle);

    while (1) {
        int choice = rand() % 4;

        switch (choice) {
            case 0:
                move_vehicle(&vehicle, MIN_SPEED, 0);
                break;
            case 1:
                move_vehicle(&vehicle, MAX_SPEED, 0);
                break;
            case 2:
                turn_vehicle(&vehicle, TURN_ANGLE);
                break;
            case 3:
                drive_vehicle(&vehicle);
                break;
            default:
                break;
        }

        display_vehicle(&vehicle);
        sleep(1);
    }

    return 0;
}