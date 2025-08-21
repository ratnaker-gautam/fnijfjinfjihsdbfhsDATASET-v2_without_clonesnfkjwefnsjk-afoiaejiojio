//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define SPEED 5

enum direction { UP, DOWN, LEFT, RIGHT };

void draw_field(void) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf(" ");
        }
        printf("\n");
    }
}

void draw_vehicle(int x, int y, enum direction dir) {
    int dx, dy;

    switch (dir) {
        case UP:
            dx = 0;
            dy = -1;
            break;
        case DOWN:
            dx = 0;
            dy = 1;
            break;
        case LEFT:
            dx = -1;
            dy = 0;
            break;
        case RIGHT:
            dx = 1;
            dy = 0;
            break;
        default:
            dx = 0;
            dy = 0;
            break;
    }

    int i;
    for (i = 0; i < 3; i++) {
        printf("  ");
        x += dx;
        y += dy;
    }
}

int main(void) {
    srand(time(NULL));

    int x = rand() % (WIDTH / 3) * 3;
    int y = rand() % (HEIGHT / 3) * 3;
    enum direction dir = rand() % 4;

    int key;
    while ((key = getchar())!= 'q') {
        switch (key) {
            case 'w':
                if (dir!= DOWN)
                    dir = UP;
                break;
            case's':
                if (dir!= UP)
                    dir = DOWN;
                break;
            case 'a':
                if (dir!= RIGHT)
                    dir = LEFT;
                break;
            case 'd':
                if (dir!= LEFT)
                    dir = RIGHT;
                break;
            default:
                break;
        }

        draw_field();
        draw_vehicle(x, y, dir);

        x += (dir == LEFT? -SPEED : dir == RIGHT? SPEED : 0);
        y += (dir == UP? -SPEED : dir == DOWN? SPEED : 0);

        if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
            printf("Crash!\n");
            break;
        }
    }

    return 0;
}