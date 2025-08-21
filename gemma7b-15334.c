//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 5

typedef struct Car {
    int x, y;
    char direction;
    int speed;
} Car;

void move_cars(Car *cars) {
    for (int i = 0; i < MAX_CARS; i++) {
        switch (cars[i].direction) {
            case 'N':
                cars[i].y--;
                break;
            case 'S':
                cars[i].y++;
                break;
            case 'E':
                cars[i].x++;
                break;
            case 'W':
                cars[i].x--;
                break;
        }
    }
}

int main() {
    srand(time(NULL));

    Car cars[MAX_CARS];
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = rand() % 10;
        cars[i].y = rand() % 10;
        cars[i].direction = 'N' + rand() % 4;
        cars[i].speed = rand() % 3;
    }

    int time = 0;
    while (1) {
        move_cars(cars);
        time++;
        if (time % 50 == 0) {
            printf("Time: %d\n", time);
            for (int i = 0; i < MAX_CARS; i++) {
                printf("Car %d: (%d, %d) Direction: %c Speed: %d\n", i + 1, cars[i].x, cars[i].y, cars[i].direction, cars[i].speed);
            }
            printf("\n");
        }

        if (cars[0].x == 10 && cars[0].y == 10) {
            printf("Congratulations! Car 1 has reached the end of the road!\n");
            break;
        }
    }

    return 0;
}