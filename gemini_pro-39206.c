//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define PADDLE_WIDTH 10

typedef struct {
    int x, y, dx, dy;
    int size;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void init_ball(Ball *ball) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dx = 1;
    ball->dy = 1;
    ball->size = 2;
}

void update_ball(Ball *ball, Paddle *paddle) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    // Bounce off the top and bottom walls
    if (ball->y <= 0 || ball->y >= HEIGHT) {
        ball->dy = -ball->dy;
    }

    // Bounce off the left and right walls
    if (ball->x <= 0 || ball->x >= WIDTH) {
        ball->dx = -ball->dx;
    }

    // Bounce off the paddle
    if (ball->x >= paddle->x && ball->x <= paddle->x + PADDLE_WIDTH &&
        ball->y >= paddle->y && ball->y <= paddle->y + 1) {
        ball->dy = -ball->dy;
    }
}

void init_paddle(Paddle *paddle) {
    paddle->x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle->y = HEIGHT - 2;
}

void update_paddle(Paddle *paddle, int key) {
    if (key == 'a' && paddle->x > 0) {
        paddle->x--;
    }
    if (key == 'd' && paddle->x < WIDTH - PADDLE_WIDTH) {
        paddle->x++;
    }
}

void draw_screen(Ball *ball, Paddle *paddle) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == ball->x && y == ball->y) {
                printf("O");
            } else if (x >= paddle->x && x <= paddle->x + PADDLE_WIDTH && y == paddle->y) {
                printf("=");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Ball ball;
    Paddle paddle;

    init_ball(&ball);
    init_paddle(&paddle);

    while (1) {
        // Get the user input
        int key = getchar();

        // Update the paddle
        update_paddle(&paddle, key);

        // Update the ball
        update_ball(&ball, &paddle);

        // Draw the screen
        draw_screen(&ball, &paddle);
    }

    return 0;
}