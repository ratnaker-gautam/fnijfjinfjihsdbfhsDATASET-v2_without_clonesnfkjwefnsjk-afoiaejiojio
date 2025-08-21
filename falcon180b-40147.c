//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} Car;

void init_cars(Car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].x = rand() % 21;
        cars[i].y = rand() % 11;
        cars[i].speed = rand() % 6 + 1;
        cars[i].direction = rand() % 2;
    }
}

void print_cars(Car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        if (cars[i].direction == 0) {
            printf("-");
        } else {
            printf("\\");
        }
    }
    printf("\n");
}

void move_cars(Car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        if (cars[i].direction == 0) {
            if (cars[i].y < 10) {
                cars[i].y++;
            } else {
                cars[i].direction = 1;
            }
        } else {
            if (cars[i].y > 0) {
                cars[i].y--;
            } else {
                cars[i].direction = 0;
            }
        }
        cars[i].x += cars[i].speed;
        if (cars[i].x >= 20) {
            cars[i].x = 0;
        }
    }
}

int main() {
    srand(time(0));
    Car cars[20];
    init_cars(cars, 20);

    while (1) {
        system("clear");
        print_cars(cars, 20);
        move_cars(cars, 20);
        usleep(100000);
    }

    return 0;
}