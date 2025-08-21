//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    int direction;
} Snake;

typedef struct {
    Point position;
} Food;

int grid[GRID_SIZE][GRID_SIZE];
Snake snake;
Food food;
int score;

void draw_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == 0 || i == GRID_SIZE - 1 || j == 0 || j == GRID_SIZE - 1) {
                printf("#");
            } else if (i == snake.position.x && j == snake.position.y) {
                printf("O");
            } else if (i == food.position.x && j == food.position.y) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_snake() {
    Point new_position = snake.position;
    switch (snake.direction) {
        case 0: // Up
            new_position.x--;
            break;
        case 1: // Right
            new_position.y++;
            break;
        case 2: // Down
            new_position.x++;
            break;
        case 3: // Left
            new_position.y--;
            break;
    }

    if (new_position.x < 0 || new_position.x >= GRID_SIZE || new_position.y < 0 || new_position.y >= GRID_SIZE) {
        printf("Game over!\n");
        exit(0);
    }

    if (new_position.x == food.position.x && new_position.y == food.position.y) {
        score++;
        food.position = (Point) {
            rand() % (GRID_SIZE - 2) + 1,
            rand() % (GRID_SIZE - 2) + 1
        };
    }

    grid[snake.position.x][snake.position.y] = 0;
    snake.position = new_position;
    grid[snake.position.x][snake.position.y] = 1;
}

void get_input() {
    char c = getchar();
    switch (c) {
        case 'w':
            snake.direction = 0;
            break;
        case 'd':
            snake.direction = 1;
            break;
        case 's':
            snake.direction = 2;
            break;
        case 'a':
            snake.direction = 3;
            break;
    }
}

int main() {
    srand(time(NULL));

    food.position = (Point) {
        rand() % (GRID_SIZE - 2) + 1,
        rand() % (GRID_SIZE - 2) + 1
    };

    grid[food.position.x][food.position.y] = 1;

    while (1) {
        draw_grid();
        get_input();
        move_snake();
    }

    return 0;
}