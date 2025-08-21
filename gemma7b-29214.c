//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_ROTATION 90

typedef struct Vehicle {
    int x, y, direction, speed;
    char status;
} Vehicle;

Vehicle vehicle;

void initialize_vehicle() {
    vehicle.x = 0;
    vehicle.y = 0;
    vehicle.direction = 0;
    vehicle.speed = 0;
    vehicle.status = 'A';
}

void move_vehicle(int direction, int speed) {
    switch (direction) {
        case 0:
            vehicle.x++;
            break;
        case 1:
            vehicle.x--;
            break;
        case 2:
            vehicle.y++;
            break;
        case 3:
            vehicle.y--;
            break;
    }

    vehicle.speed = speed;
}

void turn_vehicle(int angle) {
    vehicle.direction += angle;
    if (vehicle.direction > MAX_ROTATION) {
        vehicle.direction = MAX_ROTATION;
    } else if (vehicle.direction < 0) {
        vehicle.direction = 0;
    }
}

void update_vehicle() {
    time_t t = time(NULL);
    sleep(t % 2);

    switch (vehicle.status) {
        case 'A':
            move_vehicle(vehicle.direction, vehicle.speed);
            break;
        case 'R':
            turn_vehicle(vehicle.direction);
            break;
    }

    print_vehicle_position();
}

void print_vehicle_position() {
    printf("Vehicle position: (%d, %d)\n", vehicle.x, vehicle.y);
    printf("Direction: %d, Speed: %d\n", vehicle.direction, vehicle.speed);
}

int main() {
    initialize_vehicle();

    while (1) {
        update_vehicle();
    }

    return 0;
}