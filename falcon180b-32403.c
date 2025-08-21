//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.14159
#define MAX_SPEED 100
#define MIN_SPEED 0
#define MAX_TURN 100
#define MIN_TURN -100
#define MOVE_DISTANCE 5
#define TURN_DISTANCE 5
#define SENSOR_DISTANCE 10
#define SENSOR_ANGLE 45
#define SENSOR_WIDTH 10
#define SENSOR_HEIGHT 10
#define SENSOR_COUNT 5
#define SENSOR_SPACING (SENSOR_WIDTH + SENSOR_HEIGHT) / 2

typedef struct {
    int x;
    int y;
    int speed;
    int turn;
} Vehicle;

typedef struct {
    int x;
    int y;
} Point;

void init(Vehicle* vehicle) {
    vehicle->x = 0;
    vehicle->y = 0;
    vehicle->speed = 0;
    vehicle->turn = 0;
}

void move(Vehicle* vehicle, int distance, int turn) {
    vehicle->x += (distance * cos(vehicle->turn * PI / 180));
    vehicle->y += (distance * sin(vehicle->turn * PI / 180));
    vehicle->speed += distance;
    vehicle->turn += turn;
}

int get_sensor_value(Vehicle* vehicle, int index) {
    int x = vehicle->x + (index * SENSOR_SPACING * cos(vehicle->turn * PI / 180));
    int y = vehicle->y + (index * SENSOR_SPACING * sin(vehicle->turn * PI / 180));
    if (x >= 0 && x < 100 && y >= 0 && y < 100) {
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    Vehicle vehicle;
    init(&vehicle);
    int sensor_values[SENSOR_COUNT];
    for (int i = 0; i < SENSOR_COUNT; i++) {
        sensor_values[i] = get_sensor_value(&vehicle, i);
    }
    int move_distance = rand() % MOVE_DISTANCE + 1;
    int turn_distance = rand() % TURN_DISTANCE - MOVE_DISTANCE / 2;
    move(&vehicle, move_distance, turn_distance);
    printf("Sensor values: ");
    for (int i = 0; i < SENSOR_COUNT; i++) {
        printf("%d ", sensor_values[i]);
    }
    printf("\n");
    return 0;
}