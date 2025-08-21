//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_SPEED 100
#define MIN_SPEED 0
#define MAX_TURN 100
#define MIN_TURN -100
#define WHEEL_BASE 50
#define WHEEL_RADIUS 20
#define WHEEL_CIRCUMFERENCE (2 * PI * WHEEL_RADIUS)

typedef struct {
    double x, y;
    double speed;
    double turn;
} Vehicle;

void init_vehicle(Vehicle *vehicle) {
    vehicle->x = 0;
    vehicle->y = 0;
    vehicle->speed = 0;
    vehicle->turn = 0;
}

void move_vehicle(Vehicle *vehicle, double dt) {
    double distance = vehicle->speed * dt;
    double turn_distance = vehicle->turn * WHEEL_CIRCUMFERENCE * dt;
    double new_x = vehicle->x + cos(vehicle->turn) * distance;
    double new_y = vehicle->y + sin(vehicle->turn) * distance;
    vehicle->x = new_x;
    vehicle->y = new_y;
    vehicle->turn += turn_distance;
    if (vehicle->turn > MAX_TURN) {
        vehicle->turn = MAX_TURN;
    } else if (vehicle->turn < MIN_TURN) {
        vehicle->turn = MIN_TURN;
    }
}

void update_vehicle(Vehicle *vehicle, double dt) {
    move_vehicle(vehicle, dt);
}

void draw_vehicle(Vehicle *vehicle) {
    printf("Vehicle: (%lf, %lf)\n", vehicle->x, vehicle->y);
}

int main() {
    srand(time(NULL));
    Vehicle vehicle;
    init_vehicle(&vehicle);
    double dt = 0.1;
    for (int i = 0; i < 1000; i++) {
        double speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        double turn = rand() % (MAX_TURN - MIN_TURN + 1) + MIN_TURN;
        update_vehicle(&vehicle, dt);
        draw_vehicle(&vehicle);
        printf("Speed: %lf m/s, Turn: %lf rad/s\n", speed, turn);
        usleep(100000);
    }
    return 0;
}