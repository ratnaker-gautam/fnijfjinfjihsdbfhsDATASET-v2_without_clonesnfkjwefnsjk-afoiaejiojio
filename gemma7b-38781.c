//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 64
#define HEIGHT 32

// Define the ball structure
typedef struct Ball {
    int x, y;
    int dx, dy;
} Ball;

// Define the paddle structure
typedef struct Paddle {
    int x, y;
    int w, h;
} Paddle;

// Initialize the game variables
Ball ball;
Paddle paddle1, paddle2;

// Game loop flag
int game_on = 1;

// Function to move the ball
void move_ball() {
    ball.x += ball.dx * 0.05;
    ball.y += ball.dy * 0.05;

    // Check if the ball has hit a wall
    if (ball.x >= WIDTH - 1) {
        ball.dx *= -1;
    } else if (ball.x <= 0) {
        ball.dx *= -1;
    }

    if (ball.y >= HEIGHT - 1) {
        ball.dy *= -1;
    } else if (ball.y <= 0) {
        ball.dy *= -1;
    }
}

// Function to move the paddle
void move_paddle() {
    // AI opponent logic
    if (ball.x > paddle1.x) {
        paddle1.x++;
    } else if (ball.x < paddle1.x) {
        paddle1.x--;
    }

    // Keep the paddle within the bounds
    if (paddle1.x >= WIDTH - paddle1.w) {
        paddle1.x = WIDTH - paddle1.w;
    } else if (paddle1.x <= 0) {
        paddle1.x = 0;
    }
}

// Function to draw the game screen
void draw_screen() {
    // Clear the screen
    system("cls");

    // Draw the border
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1) {
                printf("|");
            } else if (y == 0) {
                printf("=");
            } else {
                printf(" ");
            }
        }

        printf("\n");
    }

    // Draw the paddle and ball
    printf("  %c  ", paddle1.x);
    printf("o");
    printf("  %c  ", paddle2.x);

    printf("\n");

    // Draw the ball
    printf("o");
    printf("  %c  ", ball.x);
    printf("o");

    printf("\n");
}

int main() {
    // Initialize the game variables
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = 1;
    ball.dy = 1;
    paddle1.x = 0;
    paddle1.y = HEIGHT - 1;
    paddle1.w = 10;
    paddle1.h = 80;

    // Game loop
    while (game_on) {
        move_ball();
        move_paddle();
        draw_screen();

        // Check if the ball has hit the paddle
        if (ball.x >= paddle1.x && ball.x <= paddle1.x + paddle1.w && ball.y == paddle1.y) {
            ball.dy *= -1;
        }
    }

    return 0;
}