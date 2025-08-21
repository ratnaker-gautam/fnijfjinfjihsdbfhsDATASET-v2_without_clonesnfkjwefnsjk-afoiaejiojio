//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 5

typedef struct {
    int x, y;
    char symbol;
} vehicle;

void init_screen() {
    system("clear");
    printf("+----+");
    for (int i = 0; i < WIDTH - 2; i++) {
        printf("----+");
    }
    printf("\n");
}

void draw_vehicle(vehicle v) {
    int x = (v.x * WIDTH) / 100;
    int y = (v.y * HEIGHT) / 100;

    if (v.symbol == '^') {
        printf("|");
        for (int i = 0; i < 5; i++) {
            printf(" ");
        }
        printf("|");
    } else {
        printf(" ");
        for (int i = 0; i < 5; i++) {
            printf(" ");
        }
        printf(" ");
    }
}

void move_vehicle(vehicle *v, int direction) {
    if (direction == 1 && v->x < 100) {
        v->x++;
    } else if (direction == -1 && v->x > 0) {
        v->x--;
    } else if (direction == 2 && v->y < 100) {
        v->y++;
    } else if (direction == -2 && v->y > 0) {
        v->y--;
    }
}

int main() {
    srand(time(NULL));
    vehicle car;
    car.x = rand() % 100;
    car.y = rand() % 100;
    car.symbol = '^';

    init_screen();
    while (1) {
        draw_vehicle(car);
        move_vehicle(&car, rand() % 4 - 2);
        usleep(50000);
        system("clear");
    }

    return 0;
}