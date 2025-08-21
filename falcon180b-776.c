//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define SPEED 10

enum direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

void draw_map(void) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf(" ");
        }
        printf("\n");
    }
}

void draw_vehicle(int x, int y, enum direction dir) {
    switch (dir) {
        case UP:
            printf("^");
            break;
        case DOWN:
            printf("v");
            break;
        case LEFT:
            printf("<");
            break;
        case RIGHT:
            printf(">");
            break;
    }
}

int main(void) {
    srand(time(NULL));

    int x = 0, y = 0;
    enum direction dir = RIGHT;

    draw_map();

    while (1) {
        draw_vehicle(x, y, dir);

        if (dir == RIGHT && x < WIDTH - 1) {
            x++;
        } else if (dir == LEFT && x > 0) {
            x--;
        } else if (dir == UP && y > 0) {
            y--;
        } else if (dir == DOWN && y < HEIGHT - 1) {
            y++;
        }

        if (dir == RIGHT && x < WIDTH - 1 && rand() % 2 == 0) {
            dir = DOWN;
        } else if (dir == LEFT && x > 0 && rand() % 2 == 0) {
            dir = UP;
        } else if (dir == UP && y > 0 && rand() % 2 == 0) {
            dir = LEFT;
        } else if (dir == DOWN && y < HEIGHT - 1 && rand() % 2 == 0) {
            dir = RIGHT;
        }

        usleep(100000); // 100ms delay
    }

    return 0;
}