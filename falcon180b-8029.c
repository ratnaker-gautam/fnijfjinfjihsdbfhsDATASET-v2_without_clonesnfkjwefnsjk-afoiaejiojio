//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum {
    UP = 1,
    DOWN = 2,
    LEFT = 4,
    RIGHT = 8
};

struct {
    int x, y;
    int speed;
    int direction;
} vehicle;

void init() {
    srand(time(NULL));
    vehicle.x = rand() % 640;
    vehicle.y = rand() % 480;
    vehicle.speed = rand() % 10 + 1;
    vehicle.direction = 0;
}

void draw() {
    system("clear");
    printf("Vehicle position: (%d, %d)\n", vehicle.x, vehicle.y);
    printf("Vehicle speed: %d\n", vehicle.speed);
    printf("Vehicle direction: %d\n", vehicle.direction);
}

void move(int key) {
    switch (key) {
        case UP:
            vehicle.y -= vehicle.speed;
            break;
        case DOWN:
            vehicle.y += vehicle.speed;
            break;
        case LEFT:
            vehicle.x -= vehicle.speed;
            break;
        case RIGHT:
            vehicle.x += vehicle.speed;
            break;
        default:
            break;
    }
}

int main() {
    init();
    int key;

    while (1) {
        draw();
        key = getchar();
        move(key);
        usleep(100000);
    }

    return 0;
}