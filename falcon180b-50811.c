//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MIN_SPEED 1
#define MAX_TURN 90
#define MIN_TURN -90
#define MAX_ACCELERATION 5
#define MIN_ACCELERATION 1
#define MAX_DECELERATION 5
#define MIN_DECELERATION 1
#define MAX_DISTANCE 100
#define MIN_DISTANCE 1
#define MAX_TIME 60
#define MIN_TIME 1

typedef struct {
    int speed;
    int turn;
    int acceleration;
    int deceleration;
    int distance;
    int time;
} Vehicle;

void initialize_vehicle(Vehicle *vehicle) {
    vehicle->speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    vehicle->turn = rand() % (MAX_TURN - MIN_TURN + 1) + MIN_TURN;
    vehicle->acceleration = rand() % (MAX_ACCELERATION - MIN_ACCELERATION + 1) + MIN_ACCELERATION;
    vehicle->deceleration = rand() % (MAX_DECELERATION - MIN_DECELERATION + 1) + MIN_DECELERATION;
    vehicle->distance = rand() % (MAX_DISTANCE - MIN_DISTANCE + 1) + MIN_DISTANCE;
    vehicle->time = rand() % (MAX_TIME - MIN_TIME + 1) + MIN_TIME;
}

void print_vehicle(Vehicle *vehicle) {
    printf("Speed: %d\n", vehicle->speed);
    printf("Turn: %d\n", vehicle->turn);
    printf("Acceleration: %d\n", vehicle->acceleration);
    printf("Deceleration: %d\n", vehicle->deceleration);
    printf("Distance: %d\n", vehicle->distance);
    printf("Time: %d\n", vehicle->time);
}

int main() {
    srand(time(NULL));
    Vehicle vehicle;
    initialize_vehicle(&vehicle);
    print_vehicle(&vehicle);
    return 0;
}