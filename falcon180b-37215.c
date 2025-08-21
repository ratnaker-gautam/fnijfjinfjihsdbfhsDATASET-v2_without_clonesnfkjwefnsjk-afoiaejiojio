//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_SPEED 10
#define MIN_SPEED 1
#define TURN_RATE 0.1

enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

struct {
    int x, y;
    int speed;
    int direction;
} vehicle;

void init() {
    vehicle.x = WIDTH / 2;
    vehicle.y = HEIGHT / 2;
    vehicle.speed = MIN_SPEED;
    vehicle.direction = UP;
}

void draw() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (i == vehicle.x && j == vehicle.y) {
                printf("@");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move() {
    switch (vehicle.direction) {
        case UP:
            vehicle.y--;
            break;
        case DOWN:
            vehicle.y++;
            break;
        case LEFT:
            vehicle.x--;
            break;
        case RIGHT:
            vehicle.x++;
            break;
    }
}

void turn(int turn) {
    vehicle.direction = (vehicle.direction + turn + 4) % 4;
}

int main() {
    srand(time(NULL));
    init();

    while (1) {
        system("clear");
        draw();

        int input = rand() % 4;
        if (input == 0) {
            turn(1);
        } else if (input == 1) {
            turn(-1);
        } else if (input == 2) {
            vehicle.speed = (vehicle.speed + 1) % (MAX_SPEED + 1);
        } else if (input == 3) {
            vehicle.speed = (vehicle.speed - 1 + MAX_SPEED) % (MAX_SPEED + 1);
        }

        move();

        usleep(100000);
    }

    return 0;
}