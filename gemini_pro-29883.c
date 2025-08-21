//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int dir;
} Snake;

typedef struct {
    Point pos;
} Food;

void init_snake(Snake *snake) {
    snake->pos.x = WIDTH / 2;
    snake->pos.y = HEIGHT / 2;
    snake->dir = 0;
}

void init_food(Food *food) {
    food->pos.x = rand() % WIDTH;
    food->pos.y = rand() % HEIGHT;
}

void draw_snake(Snake *snake) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (snake->pos.x == i && snake->pos.y == j) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void draw_food(Food *food) {
    printf("@");
}

void update_snake(Snake *snake) {
    switch (snake->dir) {
        case 0:
            snake->pos.y--;
            break;
        case 1:
            snake->pos.x++;
            break;
        case 2:
            snake->pos.y++;
            break;
        case 3:
            snake->pos.x--;
            break;
    }

    if (snake->pos.x < 0) snake->pos.x = WIDTH - 1;
    if (snake->pos.x >= WIDTH) snake->pos.x = 0;
    if (snake->pos.y < 0) snake->pos.y = HEIGHT - 1;
    if (snake->pos.y >= HEIGHT) snake->pos.y = 0;
}

int main() {
    srand(time(NULL));

    Snake snake;
    Food food;

    init_snake(&snake);
    init_food(&food);

    while (1) {
        draw_snake(&snake);
        draw_food(&food);

        if (snake.pos.x == food.pos.x && snake.pos.y == food.pos.y) {
            init_food(&food);
        }

        update_snake(&snake);

        sleep(1);
    }

    return 0;
}