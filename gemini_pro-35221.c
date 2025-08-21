//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int x;
    int y;
    double angle;
} Position;

typedef struct {
    int left;
    int right;
} Speed;

typedef struct {
    Position position;
    Speed speed;
} Vehicle;

void move(Vehicle *vehicle, double distance) {
    vehicle->position.x += distance * cos(vehicle->position.angle);
    vehicle->position.y += distance * sin(vehicle->position.angle);
}

void turn(Vehicle *vehicle, double angle) {
    vehicle->position.angle += angle;
}

void accelerate(Vehicle *vehicle, int acceleration) {
    vehicle->speed.left += acceleration;
    vehicle->speed.right += acceleration;
}

void decelerate(Vehicle *vehicle, int deceleration) {
    vehicle->speed.left -= deceleration;
    vehicle->speed.right -= deceleration;
}

void display(Vehicle *vehicle) {
    printf("Position: (%d, %d)\n", vehicle->position.x, vehicle->position.y);
    printf("Angle: %f\n", vehicle->position.angle);
    printf("Speed: (%d, %d)\n", vehicle->speed.left, vehicle->speed.right);
}

int main() {
    Vehicle vehicle = {
        .position = {
            .x = 0,
            .y = 0,
            .angle = 0
        },
        .speed = {
            .left = 0,
            .right = 0
        }
    };

    char command;
    while ((command = getchar()) != 'q') {
        switch (command) {
            case 'w':
                move(&vehicle, 1);
                break;
            case 's':
                move(&vehicle, -1);
                break;
            case 'a':
                turn(&vehicle, -M_PI / 12);
                break;
            case 'd':
                turn(&vehicle, M_PI / 12);
                break;
            case 'p':
                accelerate(&vehicle, 1);
                break;
            case 'l':
                decelerate(&vehicle, 1);
                break;
        }

        display(&vehicle);
    }

    return 0;
}