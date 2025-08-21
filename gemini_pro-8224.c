//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
    char c;
} Snake;

Snake snake;
char grid[HEIGHT][WIDTH];

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
}

void draw_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void init_snake() {
    snake.x = WIDTH / 2;
    snake.y = HEIGHT / 2;
    snake.c = 'O';
    grid[snake.y][snake.x] = snake.c;
}

void move_snake(int dx, int dy) {
    grid[snake.y][snake.x] = ' ';
    snake.x += dx;
    snake.y += dy;
    grid[snake.y][snake.x] = snake.c;
}

int main() {
    srand(time(NULL));

    init_grid();
    init_snake();

    while (1) {
        // Handle input
        int dx = 0, dy = 0;
        char input = getchar();
        switch (input) {
            case 'w':
                dx = 0; dy = -1;
                break;
            case 'a':
                dx = -1; dy = 0;
                break;
            case 's':
                dx = 0; dy = 1;
                break;
            case 'd':
                dx = 1; dy = 0;
                break;
            case 'q':
                return 0;
        }

        // Move the snake
        move_snake(dx, dy);

        // Draw the grid
        draw_grid();

        // Check for collisions
        if (snake.x < 0 || snake.x >= WIDTH || snake.y < 0 || snake.y >= HEIGHT) {
            printf("Game over!\n");
            return 0;
        }

        // Check for food
        if (grid[snake.y][snake.x] == '*') {
            // Eat the food
            grid[snake.y][snake.x] = snake.c;

            // Grow the snake
            int new_x = rand() % WIDTH;
            int new_y = rand() % HEIGHT;
            while (grid[new_y][new_x] != ' ') {
                new_x = rand() % WIDTH;
                new_y = rand() % HEIGHT;
            }
            grid[new_y][new_x] = '*';
        }
    }

    return 0;
}