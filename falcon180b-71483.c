//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 1000
#define MIN_SPEED 0
#define MAX_TURN 1000
#define MIN_TURN 0
#define MAX_DISTANCE 1000
#define MIN_DISTANCE 0
#define MAX_TIME 1000
#define MIN_TIME 0
#define MAX_ANGLE 90
#define MIN_ANGLE 0
#define MAX_WIDTH 100
#define MIN_WIDTH 0
#define MAX_HEIGHT 100
#define MIN_HEIGHT 0

typedef struct {
    int speed;
    int turn;
    int distance;
    int time;
    int angle;
    int width;
    int height;
} Vehicle;

void init_vehicle(Vehicle *vehicle) {
    vehicle->speed = (rand() % (MAX_SPEED - MIN_SPEED + 1)) + MIN_SPEED;
    vehicle->turn = (rand() % (MAX_TURN - MIN_TURN + 1)) + MIN_TURN;
    vehicle->distance = (rand() % (MAX_DISTANCE - MIN_DISTANCE + 1)) + MIN_DISTANCE;
    vehicle->time = (rand() % (MAX_TIME - MIN_TIME + 1)) + MIN_TIME;
    vehicle->angle = (rand() % (MAX_ANGLE - MIN_ANGLE + 1)) + MIN_ANGLE;
    vehicle->width = (rand() % (MAX_WIDTH - MIN_WIDTH + 1)) + MIN_WIDTH;
    vehicle->height = (rand() % (MAX_HEIGHT - MIN_HEIGHT + 1)) + MIN_HEIGHT;
}

void print_vehicle(Vehicle *vehicle) {
    printf("Speed: %d\n", vehicle->speed);
    printf("Turn: %d\n", vehicle->turn);
    printf("Distance: %d\n", vehicle->distance);
    printf("Time: %d\n", vehicle->time);
    printf("Angle: %d\n", vehicle->angle);
    printf("Width: %d\n", vehicle->width);
    printf("Height: %d\n", vehicle->height);
}

int main() {
    srand(time(NULL));
    Vehicle vehicle;
    init_vehicle(&vehicle);
    print_vehicle(&vehicle);
    return 0;
}