//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>

#define MAX_SPEED 10
#define MAX_TURN 90

typedef struct Car {
    int x;
    int y;
    int speed;
    int turn;
} Car;

Car car;

void move_car(int direction, int distance) {
    switch (direction) {
        case 0:
            car.x += distance;
            break;
        case 1:
            car.y += distance;
            break;
        case 2:
            car.x -= distance;
            break;
        case 3:
            car.y -= distance;
            break;
    }
}

void turn_car(int angle) {
    car.turn += angle;
    if (car.turn > MAX_TURN) {
        car.turn = MAX_TURN;
    } else if (car.turn < 0) {
        car.turn = 0;
    }
}

int main() {
    car.x = 0;
    car.y = 0;
    car.speed = 0;
    car.turn = 0;

    // Simulate remote control commands
    move_car(1, 5);
    turn_car(30);
    move_car(0, 10);
    turn_car(-20);
    move_car(2, 7);

    // Print the car's position
    printf("x: %d, y: %d\n", car.x, car.y);

    return 0;
}