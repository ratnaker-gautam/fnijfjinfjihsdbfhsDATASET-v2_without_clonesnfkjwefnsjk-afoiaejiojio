//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define SPEED 5
#define DELAY 100

enum direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

struct vehicle {
    int x, y;
    enum direction dir;
};

void draw_vehicle(struct vehicle v) {
    int i, j;
    for (i = 0; i < v.y; i++) {
        printf(" ");
    }
    for (j = 0; j < v.x; j++) {
        printf("#");
    }
}

void move_vehicle(struct vehicle *v, enum direction d) {
    switch (d) {
        case UP:
            v->y -= SPEED;
            break;
        case DOWN:
            v->y += SPEED;
            break;
        case LEFT:
            v->x -= SPEED;
            break;
        case RIGHT:
            v->x += SPEED;
            break;
    }
}

int main() {
    srand(time(NULL));
    struct vehicle v = {0, 0, LEFT};
    int running = 1;

    while (running) {
        system("clear");
        draw_vehicle(v);
        printf("\n");
        int input = rand() % 4;
        move_vehicle(&v, (enum direction) input);
        usleep(DELAY * 1000);
    }

    return 0;
}