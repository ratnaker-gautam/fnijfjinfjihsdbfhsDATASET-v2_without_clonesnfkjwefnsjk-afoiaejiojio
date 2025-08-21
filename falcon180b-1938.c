//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 4
#define MAX_TURN 90
#define MIN_TURN -90
#define CENTER_TURN 0
#define FORWARD 0
#define BACKWARD 1
#define LEFT 2
#define RIGHT 3

struct {
    int speed;
    int turn;
    int direction;
} vehicle;

void move(int speed, int turn) {
    printf("Moving at %d mph, turning %d degrees\n", speed, turn);
}

void turn_left() {
    vehicle.turn = (vehicle.turn + 10) % MAX_TURN;
    if (vehicle.turn > MAX_TURN / 2) {
        vehicle.direction = LEFT;
    } else {
        vehicle.direction = FORWARD;
    }
}

void turn_right() {
    vehicle.turn = (vehicle.turn - 10) % MAX_TURN;
    if (vehicle.turn < -MAX_TURN / 2) {
        vehicle.direction = RIGHT;
    } else {
        vehicle.direction = FORWARD;
    }
}

void accelerate() {
    if (vehicle.speed < MAX_SPEED) {
        vehicle.speed++;
    }
}

void decelerate() {
    if (vehicle.speed > 0) {
        vehicle.speed--;
    }
}

void stop() {
    vehicle.speed = 0;
    vehicle.direction = FORWARD;
}

void main() {
    srand(time(NULL));
    vehicle.speed = 0;
    vehicle.turn = CENTER_TURN;
    vehicle.direction = FORWARD;

    while (1) {
        int choice = rand() % 4;

        switch (choice) {
            case 0:
                move(vehicle.speed, vehicle.turn);
                break;
            case 1:
                turn_left();
                break;
            case 2:
                turn_right();
                break;
            case 3:
                accelerate();
                break;
            default:
                decelerate();
                break;
        }

        if (vehicle.speed == 0) {
            printf("Vehicle stopped\n");
        } else if (vehicle.direction == FORWARD) {
            printf("Vehicle moving forward\n");
        } else if (vehicle.direction == BACKWARD) {
            printf("Vehicle moving backward\n");
        } else if (vehicle.direction == LEFT) {
            printf("Vehicle turning left\n");
        } else {
            printf("Vehicle turning right\n");
        }

        printf("Current speed: %d mph, turn: %d degrees\n\n", vehicle.speed, vehicle.turn);
    }
}