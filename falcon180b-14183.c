//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 5
#define DELAY 100

enum {
    UP = 1,
    DOWN = 2,
    LEFT = 4,
    RIGHT = 8
};

void draw_track(int x, int y, int width, int height) {
    printf("\n");
    for (int i = 0; i < width; i++) {
        printf("=");
    }
    printf("\n");
    for (int i = 0; i < height; i++) {
        printf("-");
        if (i == y && x >= 0 && x < width) {
            printf("X");
        }
    }
    printf("\n");
    for (int i = 0; i < width; i++) {
        printf("=");
    }
    printf("\n");
}

void move_vehicle(int x, int y, int direction) {
    switch (direction) {
        case UP:
            y--;
            break;
        case DOWN:
            y++;
            break;
        case LEFT:
            x--;
            break;
        case RIGHT:
            x++;
            break;
    }
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        printf("CRASH!!!\n");
        exit(0);
    }
}

int main() {
    srand(time(NULL));
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    int speed = SPEED;
    int direction = UP;

    draw_track(x, y, WIDTH, HEIGHT);

    while (1) {
        printf("Press arrow keys to control the vehicle.\n");
        printf("Press 'q' to quit.\n");
        int ch = getchar();
        if (ch == 'q') {
            break;
        }
        switch (ch) {
            case 'w':
            case 'W':
                direction = (direction & ~DOWN) | UP;
                break;
            case's':
            case 'S':
                direction = (direction & ~UP) | DOWN;
                break;
            case 'a':
            case 'A':
                direction = (direction & ~RIGHT) | LEFT;
                break;
            case 'd':
            case 'D':
                direction = (direction & ~LEFT) | RIGHT;
                break;
        }
        move_vehicle(x, y, direction);
        draw_track(x, y, WIDTH, HEIGHT);
        usleep(DELAY * speed);
    }

    return 0;
}