//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
} point;

typedef struct {
    point pos;
    int dir;
} robot;

void init(robot *r) {
    r->pos.x = WIDTH / 2;
    r->pos.y = HEIGHT / 2;
    r->dir = 0;
}

void move(robot *r) {
    switch (r->dir) {
        case 0:  // North
            r->pos.y--;
            break;
        case 1:  // East
            r->pos.x++;
            break;
        case 2:  // South
            r->pos.y++;
            break;
        case 3:  // West
            r->pos.x--;
            break;
    }
}

void turn(robot *r, int dir) {
    r->dir = (r->dir + dir) % 4;
}

void display(robot *r) {
    char screen[WIDTH][HEIGHT];

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            screen[i][j] = ' ';
        }
    }

    screen[r->pos.x][r->pos.y] = 'R';

    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            printf("%c", screen[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    robot r;
    init(&r);

    while (1) {
        display(&r);

        int cmd = getchar();
        switch (cmd) {
            case 'w':
            case 'W':
                move(&r);
                break;
            case 'a':
            case 'A':
                turn(&r, -1);
                break;
            case 'd':
            case 'D':
                turn(&r, 1);
                break;
            case 'q':
            case 'Q':
                return 0;
        }
    }

    return 0;
}