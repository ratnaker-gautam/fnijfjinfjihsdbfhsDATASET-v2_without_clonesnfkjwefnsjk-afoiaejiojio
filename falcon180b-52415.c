//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point center;
    Point direction;
    double speed;
} Vehicle;

void init_random_seed() {
    srand(time(NULL));
}

Point random_point(double max_distance) {
    Point point;
    point.x = rand() % 100;
    point.y = rand() % 100;

    double distance = sqrt(point.x*point.x + point.y*point.y);
    while (distance < max_distance) {
        point.x = rand() % 100;
        point.y = rand() % 100;
        distance = sqrt(point.x*point.x + point.y*point.y);
    }

    return point;
}

Vehicle random_vehicle(double max_speed) {
    Vehicle vehicle;
    vehicle.center = random_point(50);
    vehicle.direction = (Point){0, 1};
    vehicle.speed = rand() % 101 / 100.0;

    while (vehicle.speed > max_speed) {
        vehicle.speed = rand() % 101 / 100.0;
    }

    return vehicle;
}

void print_vehicle(Vehicle vehicle) {
    printf("Vehicle at (%d, %d) moving %.2f units per second\n",
           vehicle.center.x, vehicle.center.y, vehicle.speed);
}

int main() {
    init_random_seed();

    int num_vehicles = 10;
    Vehicle vehicles[num_vehicles];

    for (int i = 0; i < num_vehicles; i++) {
        vehicles[i] = random_vehicle(5);
        print_vehicle(vehicles[i]);
    }

    return 0;
}