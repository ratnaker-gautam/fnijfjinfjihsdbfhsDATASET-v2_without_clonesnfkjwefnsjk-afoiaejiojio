//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int speed;
} Car;

Car cars[100];
int num_cars = 0;

void add_car(int x, int y, int speed) {
    Car new_car;
    new_car.x = x;
    new_car.y = y;
    new_car.speed = speed;

    cars[num_cars] = new_car;
    num_cars++;
}

void move_cars() {
    int i;
    for (i = 0; i < num_cars; i++) {
        cars[i].x += (rand() % 10) - 5;
        cars[i].y += (rand() % 10) - 5;
    }
}

void print_cars() {
    int i;
    for (i = 0; i < num_cars; i++) {
        printf("%d, %d, %d\n", cars[i].x, cars[i].y, cars[i].speed);
    }
}

int main() {
    srand(time(0));

    add_car(100, 100, 10);
    add_car(150, 150, 20);
    add_car(50, 50, 5);

    move_cars();
    print_cars();

    return 0;
}