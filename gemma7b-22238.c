//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 5
#define BALL_SIZE 2
#define PADDLE_SIZE 4

char map[MAP_SIZE][MAP_SIZE] = {{0, 0, 0, 0, 0},
    {0, 0, 1, 0, 0},
    {0, 0, 1, 1, 0},
    {0, 0, 1, 1, 0},
    {0, 0, 0, 0, 0}};

int ball_x = 2;
int ball_y = 2;
int paddle_x = 1;
int paddle_y = MAP_SIZE - 1;

void draw_map() {
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            printf("%c ", map[y][x]);
        }
        printf("\n");
    }
}

void move_ball() {
    switch (map[ball_y][ball_x]) {
        case 1:
            ball_x++;
            break;
        case 2:
            ball_x--;
            break;
        case 3:
            ball_y++;
            break;
        case 4:
            ball_y--;
            break;
    }
}

void move_paddle() {
    int direction = rand() % 2;
    switch (direction) {
        case 0:
            paddle_x--;
            break;
        case 1:
            paddle_x++;
            break;
    }
}

int main() {
    srand(time(NULL));
    while (1) {
        draw_map();
        move_ball();
        move_paddle();
        if (map[ball_y][ball_x] == 5) {
            printf("Game Over!");
            break;
        }
        if (ball_x == paddle_x && ball_y == paddle_y) {
            printf("You Win!");
            break;
        }
    }
    return 0;
}