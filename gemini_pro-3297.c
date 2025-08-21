//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: complex
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#define MAP_WIDTH 80
#define MAP_HEIGHT 25
typedef struct {
    int x, y;
    int dir;
    int alive;
} Snake;

Snake snake = {MAP_WIDTH / 2, MAP_HEIGHT / 2, 0, 1};
char map[MAP_HEIGHT][MAP_WIDTH];
int score = 0;
int food_x, food_y;
int game_over;

void init_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = ' ';
        }
    }
}

void print_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void move_snake() {
    int new_x = snake.x + (snake.dir == 0 ? -1 : snake.dir == 2 ? 1 : 0);
    int new_y = snake.y + (snake.dir == 1 ? -1 : snake.dir == 3 ? 1 : 0);
    if (new_x < 0 || new_x >= MAP_WIDTH || new_y < 0 || new_y >= MAP_HEIGHT) {
        game_over = 1;
        return;
    }
    if (map[new_y][new_x] == 'X') {
        game_over = 1;
        return;
    }
    snake.x = new_x;
    snake.y = new_y;
    if (map[snake.y][snake.x] == '*') {
        score++;
        food_x = rand() % MAP_WIDTH;
        food_y = rand() % MAP_HEIGHT;
        while (map[food_y][food_x] != ' ') {
            food_x = rand() % MAP_WIDTH;
            food_y = rand() % MAP_HEIGHT;
        }
        map[food_y][food_x] = '*';
    }
    map[snake.y][snake.x] = 'X';
}

void handle_input() {
    char c = getchar();
    switch (c) {
        case 'w':
            if (snake.dir != 3) snake.dir = 1;
            break;
        case 'a':
            if (snake.dir != 2) snake.dir = 0;
            break;
        case 's':
            if (snake.dir != 1) snake.dir = 3;
            break;
        case 'd':
            if (snake.dir != 0) snake.dir = 2;
            break;
    }
}

int main() {
    srand(time(NULL));
    init_map();
    food_x = rand() % MAP_WIDTH;
    food_y = rand() % MAP_HEIGHT;
    map[food_y][food_x] = '*';
    while (!game_over) {
        print_map();
        handle_input();
        move_snake();
    }
    printf("Game Over! Score: %d\n", score);
    return 0;
}