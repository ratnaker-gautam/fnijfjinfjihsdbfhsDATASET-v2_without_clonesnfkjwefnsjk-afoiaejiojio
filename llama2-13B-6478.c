//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define MAX_SNAKES 3

typedef struct {
    int x;
    int y;
} snake_t;

snake_t snake[MAX_SNAKES];
int food_x, food_y;
int score = 0;

void init_snake() {
    int i;
    for (i = 0; i < MAX_SNAKES; i++) {
        snake[i].x = rand() % MAX_COLS;
        snake[i].y = rand() % MAX_ROWS;
    }
}

void move_snake() {
    int i, j;
    for (i = 0; i < MAX_SNAKES; i++) {
        j = (snake[i].x + snake[i].y * MAX_COLS) % MAX_COLS;
        if (j == snake[0].x && j == snake[0].y) {
            // If the snake head is at the same position as the tail,
            // we need to move the tail to a new position
            snake[0].x = rand() % MAX_COLS;
            snake[0].y = rand() % MAX_ROWS;
        }
        snake[i].x = j;
    }
}

void draw_snake() {
    int i, j;
    for (i = 0; i < MAX_SNAKES; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (snake[i].x == j && snake[i].y == j % MAX_ROWS) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void check_collision() {
    int i, j;
    for (i = 0; i < MAX_SNAKES; i++) {
        for (j = 0; j < MAX_SNAKES; j++) {
            if (i != j && snake[i].x == snake[j].x && snake[i].y == snake[j].y) {
                // Collision detected! Game over!
                printf("Game Over! You ate your own tail.\n");
                return;
            }
        }
    }
}

void eat_food() {
    int i, j;
    for (i = 0; i < MAX_SNAKES; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (snake[i].x == j && snake[i].y == j % MAX_ROWS) {
                // Eat the food!
                score++;
                food_x = j;
                food_y = j % MAX_ROWS;
                snake[i].x = j;
                snake[i].y = j % MAX_ROWS;
                break;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_snake();
    move_snake();
    draw_snake();
    check_collision();
    eat_food();
    return 0;
}