//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Screen dimensions
#define WIDTH 80
#define HEIGHT 25

// Paddle dimensions
#define PADDLE_WIDTH 5
#define PADDLE_HEIGHT 2

// Ball dimensions
#define BALL_WIDTH 1
#define BALL_HEIGHT 1

// Speed of the game
#define SPEED 5

// Define the paddles
typedef struct Paddle {
    int x;
    int y;
} Paddle;

// Define the ball
typedef struct Ball {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

// Initialize the game
void init(Paddle *paddle1, Paddle *paddle2, Ball *ball) {
    // Initialize the paddles
    paddle1->x = 5;
    paddle1->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    paddle2->x = WIDTH - PADDLE_WIDTH - 5;
    paddle2->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    // Initialize the ball
    ball->x = WIDTH / 2 - BALL_WIDTH / 2;
    ball->y = HEIGHT / 2 - BALL_HEIGHT / 2;
    ball->dx = SPEED;
    ball->dy = SPEED;
}

// Move the paddles
void move_paddles(Paddle *paddle1, Paddle *paddle2, char key) {
    // Move the first paddle up
    if (key == 'w' && paddle1->y > 0) {
        paddle1->y -= SPEED;
    }

    // Move the first paddle down
    else if (key == 's' && paddle1->y + PADDLE_HEIGHT < HEIGHT) {
        paddle1->y += SPEED;
    }

    // Move the second paddle up
    if (key == 'i' && paddle2->y > 0) {
        paddle2->y -= SPEED;
    }

    // Move the second paddle down
    else if (key == 'k' && paddle2->y + PADDLE_HEIGHT < HEIGHT) {
        paddle2->y += SPEED;
    }
}

// Move the ball
void move_ball(Ball *ball, Paddle *paddle1, Paddle *paddle2) {
    // Bounce the ball off the top or bottom of the screen
    if (ball->y <= 0 || ball->y + BALL_HEIGHT >= HEIGHT) {
        ball->dy *= -1;
    }

    // Bounce the ball off the left or right paddle
    if (ball->x <= paddle1->x + PADDLE_WIDTH && ball->y >= paddle1->y && ball->y <= paddle1->y + PADDLE_HEIGHT) {
        ball->dx *= -1;
    } else if (ball->x >= paddle2->x - BALL_WIDTH && ball->y >= paddle2->y && ball->y <= paddle2->y + PADDLE_HEIGHT) {
        ball->dx *= -1;
    }

    // Move the ball
    ball->x += ball->dx;
    ball->y += ball->dy;
}

// Draw the game
void draw(Paddle *paddle1, Paddle *paddle2, Ball *ball) {
    // Clear the screen
    printf("\033[2J");

    // Draw the top and bottom walls
    for (int i = 0; i < WIDTH; i++) {
        printf("#");
    }
    printf("\n");

    for (int i = 0; i < HEIGHT - 1; i++) {
        // Draw the left and right walls
        printf("#");

        // Draw the paddles
        if (i >= paddle1->y && i < paddle1->y + PADDLE_HEIGHT) {
            for (int j = 0; j < PADDLE_WIDTH; j++) {
                printf("|");
            }
        } else {
            printf(" ");
        }

        if (i >= paddle2->y && i < paddle2->y + PADDLE_HEIGHT) {
            for (int j = 0; j < PADDLE_WIDTH; j++) {
                printf("|");
            }
        } else {
            printf(" ");
        }

        // Draw the ball
        if (i >= ball->y && i < ball->y + BALL_HEIGHT) {
            for (int j = 0; j < BALL_WIDTH; j++) {
                printf("o");
            }
        } else {
            printf(" ");
        }

        // Draw the right and left walls
        printf("#\n");
    }

    // Draw the bottom and top walls
    for (int i = 0; i < WIDTH; i++) {
        printf("#");
    }
    printf("\n");
}

// Check if the game is over
int is_game_over(Ball *ball) {
    return ball->x <= 0 || ball->x >= WIDTH;
}

// Main game loop
int main() {
    // Initialize the game
    Paddle paddle1, paddle2;
    Ball ball;
    init(&paddle1, &paddle2, &ball);

    // Main game loop
    while (!is_game_over(&ball)) {
        // Draw the game
        draw(&paddle1, &paddle2, &ball);

        // Move the paddles
        move_paddles(&paddle1, &paddle2, getchar());

        // Move the ball
        move_ball(&ball, &paddle1, &paddle2);

        // Sleep for a bit to slow down the game
        usleep(100000);
    }

    // Game over
    printf("Game over!\n");

    return 0;
}