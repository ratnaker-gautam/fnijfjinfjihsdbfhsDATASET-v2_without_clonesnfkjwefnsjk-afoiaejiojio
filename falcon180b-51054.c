//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 3
#define DELAY 10000

enum {
    UP = 1,
    DOWN,
    LEFT,
    RIGHT,
    ACCELERATE,
    BRAKE
};

typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} vehicle;

void init_screen() {
    system("clear");
    printf("+%c+", '-', WIDTH);
    printf("\n");
    for (int i = 0; i < HEIGHT; i++) {
        printf("|");
        for (int j = 0; j < WIDTH; j++) {
            printf(" ");
        }
        printf("|\n");
    }
    printf("+%c+", '-', WIDTH);
}

void draw_vehicle(vehicle v) {
    int x = v.x;
    int y = v.y;
    int speed = v.speed;
    int direction = v.direction;

    switch (direction) {
        case UP:
            printf(" ");
            printf(" ");
            printf("^");
            break;
        case DOWN:
            printf(" ");
            printf(" ");
            printf("v");
            break;
        case LEFT:
            printf(" ");
            printf(" ");
            printf("<");
            break;
        case RIGHT:
            printf(" ");
            printf(" ");
            printf(">");
            break;
    }
}

void move_vehicle(vehicle *v, int key) {
    switch (key) {
        case UP:
            v->direction = UP;
            v->speed = SPEED;
            break;
        case DOWN:
            v->direction = DOWN;
            v->speed = -SPEED;
            break;
        case LEFT:
            v->direction = LEFT;
            v->speed = -SPEED;
            break;
        case RIGHT:
            v->direction = RIGHT;
            v->speed = SPEED;
            break;
        case ACCELERATE:
            v->speed += 1;
            break;
        case BRAKE:
            v->speed -= 1;
            break;
    }
}

int main() {
    srand(time(NULL));

    vehicle v = {0, HEIGHT / 2, SPEED, LEFT};

    init_screen();

    while (1) {
        draw_vehicle(v);
        printf("\n");
        fflush(stdout);

        int key = rand() % 6;
        move_vehicle(&v, key);

        usleep(DELAY);
    }

    return 0;
}