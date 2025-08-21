//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} vehicle;

void draw_vehicle(vehicle v, char *color) {
    printf("Vehicle (%s): ", color);
    for (int i = 0; i < v.speed; i++) {
        printf("-");
    }
    printf("\n");
}

void move_vehicle(vehicle *v) {
    v->x += v->speed * v->direction;
    if (v->x < 0) {
        v->x = 0;
        v->direction = 1;
    } else if (v->x >= 80) {
        v->x = 79;
        v->direction = -1;
    }
}

int main() {
    srand(time(NULL));

    vehicle car;
    car.x = rand() % 80;
    car.y = rand() % 24;
    car.speed = 3;
    car.direction = rand() % 2;

    draw_vehicle(car, "red");

    while (1) {
        system("clear");
        draw_vehicle(car, "red");
        move_vehicle(&car);
        usleep(100000);
    }

    return 0;
}