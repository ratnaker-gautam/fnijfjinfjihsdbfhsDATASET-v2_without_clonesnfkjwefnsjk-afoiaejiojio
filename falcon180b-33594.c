//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    Point dir;
    int speed;
} Vehicle;

void init_vehicle(Vehicle* v, int x, int y, int dir, int speed) {
    v->pos.x = x;
    v->pos.y = y;
    v->dir.x = dir;
    v->dir.y = 0;
    v->speed = speed;
}

void move_vehicle(Vehicle* v) {
    Point new_pos = {v->pos.x + v->dir.x, v->pos.y + v->dir.y};
    if (new_pos.x < 0 || new_pos.x >= MAX_SIZE || new_pos.y < 0 || new_pos.y >= MAX_SIZE) {
        v->dir.x = -v->dir.x;
        v->dir.y = -v->dir.y;
    }
    v->pos = new_pos;
}

int main() {
    Vehicle car;
    init_vehicle(&car, 0, 0, 1, 10);

    while (1) {
        system("clear");
        printf("Remote Control Vehicle Simulation\n");
        printf("Press arrow keys to control the car\n");
        printf("Current position: (%d, %d)\n", car.pos.x, car.pos.y);

        char ch = getchar();
        switch (ch) {
            case 'w':
                car.dir.y = -1;
                break;
            case's':
                car.dir.y = 1;
                break;
            case 'a':
                car.dir.x = -1;
                break;
            case 'd':
                car.dir.x = 1;
                break;
            default:
                car.dir.x = car.dir.y = 0;
        }

        move_vehicle(&car);
        printf("New position: (%d, %d)\n", car.pos.x, car.pos.y);
        usleep(100000);
    }

    return 0;
}