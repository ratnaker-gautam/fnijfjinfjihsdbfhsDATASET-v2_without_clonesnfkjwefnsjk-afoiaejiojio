//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MIN_SPEED 1
#define MAX_TURN 90
#define MIN_TURN 0
#define MAX_DISTANCE 100
#define MIN_DISTANCE 1
#define MAX_WIDTH 50
#define MIN_WIDTH 1

// structure to hold vehicle data
typedef struct {
    int speed;
    int turn;
    int distance;
    int width;
} vehicle_t;

// function prototypes
void generate_random_vehicle(vehicle_t* vehicle);
void print_vehicle(const vehicle_t* vehicle);
int main() {
    srand(time(0));

    // create a new vehicle
    vehicle_t vehicle;
    generate_random_vehicle(&vehicle);
    printf("Sherlock Holmes' Remote Control Vehicle:\n");
    print_vehicle(&vehicle);

    return 0;
}

// generate a random vehicle with random speeds, turns, distances, and widths
void generate_random_vehicle(vehicle_t* vehicle) {
    vehicle->speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    vehicle->turn = rand() % (MAX_TURN - MIN_TURN + 1) + MIN_TURN;
    vehicle->distance = rand() % (MAX_DISTANCE - MIN_DISTANCE + 1) + MIN_DISTANCE;
    vehicle->width = rand() % (MAX_WIDTH - MIN_WIDTH + 1) + MIN_WIDTH;
}

// print the vehicle data
void print_vehicle(const vehicle_t* vehicle) {
    printf("Speed: %d\n", vehicle->speed);
    printf("Turn: %d\n", vehicle->turn);
    printf("Distance: %d\n", vehicle->distance);
    printf("Width: %d\n", vehicle->width);
}