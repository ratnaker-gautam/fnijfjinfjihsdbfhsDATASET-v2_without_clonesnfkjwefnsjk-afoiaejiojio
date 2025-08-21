//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 2

typedef struct {
    int x, y;
} Point;

void draw_road(Point car) {
    int i;
    for (i = 0; i < car.y; i++) {
        printf("_");
    }
    printf("\n");
}

void draw_car(Point car) {
    printf("+---+");
    printf("\n");
    printf("|   |");
    printf("\n");
    printf("+   +");
}

void move_car(Point *car) {
    car->x += SPEED;
}

int main() {
    srand(time(NULL));
    Point car = {0, 0};
    int road[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            road[i][j] = rand() % 2;
        }
    }

    while (1) {
        system("clear");
        draw_road(car);
        draw_car(car);

        if (road[car.y][car.x] == 1) {
            printf("Crash!\n");
            exit(0);
        }

        move_car(&car);

        if (car.x >= WIDTH) {
            car.x = 0;
            car.y++;
        }
    }

    return 0;
}