//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 5
#define HEIGHT 5

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

int map[WIDTH][HEIGHT] = {{0, 0, 0, 0, 0},
    {0, 1, 1, 0, 0},
    {0, 1, 1, 1, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0}};

int ball_x = 0;
int ball_y = 0;
int direction = RIGHT;

void draw_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (map[x][y] == 1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void move_ball() {
    switch (direction) {
        case LEFT:
            ball_x--;
            break;
        case RIGHT:
            ball_x++;
            break;
        case UP:
            ball_y--;
            break;
        case DOWN:
            ball_y++;
            break;
    }

    if (ball_x < 0 || ball_x >= WIDTH) {
        direction = (direction == LEFT) ? RIGHT : LEFT;
    }

    if (ball_y < 0 || ball_y >= HEIGHT) {
        direction = (direction == UP) ? DOWN : UP;
    }
}

int main() {
    draw_map();
    move_ball();
    draw_map();

    return 0;
}