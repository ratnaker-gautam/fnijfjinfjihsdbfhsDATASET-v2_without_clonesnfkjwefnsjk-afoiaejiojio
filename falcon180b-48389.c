//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define MAX_SPEED 10
#define MIN_SPEED 1

enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

struct Vehicle {
    int x;
    int y;
    int speed;
    enum Direction direction;
};

void init_vehicle(struct Vehicle* vehicle) {
    vehicle->x = rand() % WIDTH;
    vehicle->y = rand() % HEIGHT;
    vehicle->speed = MIN_SPEED;
    vehicle->direction = UP;
}

void move_vehicle(struct Vehicle* vehicle) {
    switch (vehicle->direction) {
        case UP:
            vehicle->y--;
            break;
        case DOWN:
            vehicle->y++;
            break;
        case LEFT:
            vehicle->x--;
            break;
        case RIGHT:
            vehicle->x++;
            break;
    }
}

void print_vehicle(struct Vehicle* vehicle) {
    printf("Vehicle is at (%d, %d) and moving %s\n", vehicle->x, vehicle->y, vehicle->direction == UP? "up" : vehicle->direction == DOWN? "down" : vehicle->direction == LEFT? "left" : "right");
}

void accelerate_vehicle(struct Vehicle* vehicle) {
    if (vehicle->speed < MAX_SPEED) {
        vehicle->speed++;
    }
}

void decelerate_vehicle(struct Vehicle* vehicle) {
    if (vehicle->speed > MIN_SPEED) {
        vehicle->speed--;
    }
}

void turn_vehicle(struct Vehicle* vehicle, enum Direction direction) {
    vehicle->direction = direction;
}

void remote_control_vehicle(struct Vehicle* vehicle) {
    printf("Press 'a' to accelerate, 'z' to decelerate, 'w' to turn left,'s' to turn right, 'q' to quit.\n");

    char input;
    while ((input = getchar())!= 'q') {
        switch (input) {
            case 'a':
                accelerate_vehicle(vehicle);
                break;
            case 'z':
                decelerate_vehicle(vehicle);
                break;
            case 'w':
                turn_vehicle(vehicle, LEFT);
                break;
            case's':
                turn_vehicle(vehicle, RIGHT);
                break;
            default:
                printf("Invalid input: %c\n", input);
        }

        print_vehicle(vehicle);
        usleep(100000);
    }

    printf("Exiting...\n");
}

int main() {
    srand(time(NULL));

    struct Vehicle vehicle;
    init_vehicle(&vehicle);

    remote_control_vehicle(&vehicle);

    return 0;
}