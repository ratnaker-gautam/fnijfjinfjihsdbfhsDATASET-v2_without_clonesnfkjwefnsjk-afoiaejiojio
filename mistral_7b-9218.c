//MISTRAL-7B DATASET v1.0 Category: Terminal Based Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 12
#define SNAKE_SIZE 10
#define FOOD_SIZE 1

typedef struct { int x, y; } pos_t;

pos_t snake[SNAKE_SIZE];
pos_t food;
int dx, dy;
int game_over = 0;

void print_screen() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++)
            putchar((i == HEIGHT - 1 || j == WIDTH - 1) ? '#' : ' ');
        putchar('\n');
    }

    putchar('\033[H'); // move cursor to home position

    for (i = 0; i < SNAKE_SIZE; i++) {
        putchar((i == 0) ? '@' : 'O');
        printf((i == 0) ? " %d,%d" : "", snake[i].x, snake[i].y);
    }

    printf(" %d,%d%c", food.x, food.y, (game_over) ? '\n' : ' ');
}

void move_snake() {
    pos_t head = snake[0];

    head.x += dx;
    head.y += dy;

    if (head.x < 0 || head.x >= WIDTH || head.y < 0 || head.y >= HEIGHT) {
        game_over = 1;
        return;
    }

    if (head.x == food.x && head.y == food.y) {
        int i;
        for (i = SNAKE_SIZE - 1; i > 0; i--)
            snake[i] = snake[i - 1];
        snake[0].x += dx;
        snake[0].y += dy;
        food.x = rand() % WIDTH;
        food.y = rand() % HEIGHT;
    } else {
        snake[SNAKE_SIZE - 1] = snake[SNAKE_SIZE - 2];
    }
}

void input() {
    int c;

    if ((c = getchar()) != EOF) {
        switch (c) {
            case 'a': dx = -1; dy = 0; break;
            case 's': dx = 0; dy = 1; break;
            case 'd': dx = 1; dy = 0; break;
            case 'w': dx = 0; dy = -1; break;
            default: break;
        }
    }
}

void main() {
    srand(time(NULL));

    food.x = rand() % WIDTH;
    food.y = rand() % HEIGHT;

    snake[0].x = WIDTH / 2;
    snake[0].y = HEIGHT / 2;

    while (!game_over) {
        print_screen();
        input();
        move_snake();
        usleep(100000);
    }

    printf("\nGame Over!");
}