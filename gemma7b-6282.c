//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: modular
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

// Define the ball structure
typedef struct Ball {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

// Define the paddle structure
typedef struct Paddle {
    int x;
    int y;
    int w;
    int h;
    int speed;
} Paddle;

// Initialize the ball
Ball ball = { WIDTH / 2, HEIGHT / 2, 1, 1 };

// Initialize the paddles
Paddle paddle1 = { WIDTH / 4, HEIGHT - 10, 10, 80, 5 };
Paddle paddle2 = { WIDTH - 10 - 10, HEIGHT - 10, 10, 80, 5 };

// Game loop flag
int game_loop = 1;

// AI opponent function
void ai_opponent() {
    // Calculate the next move
    int next_move = rand() % 2;

    // Move the paddle up or down
    if (next_move == 0) {
        paddle2.y--;
    } else {
        paddle2.y++;
    }
}

// Main game loop
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (game_loop) {
        // Draw the game board
        draw_board();

        // Move the ball
        move_ball();

        // Check if the ball has hit a paddle
        if (check_collision()) {
            // Bounce the ball off the paddle
            bounce_ball();
        }

        // Check if the ball has reached the edge of the screen
        if (ball.x < 0 || ball.x >= WIDTH) {
            // Game over
            game_loop = 0;
        }

        // AI opponent move
        ai_opponent();

        // Sleep for a while
        sleep(0.05);
    }

    // Game over message
    printf("Game over!");

    return 0;
}

// Draw the game board
void draw_board() {
    // Print the border
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", '-');
        }
        printf("\n");
    }

    // Print the ball
    printf("%c", 'o');

    // Print the paddles
    printf("%c", '|');
    printf("%c", '_');
    printf("%c", '|');
    printf("\n");
    printf("%c", '_');
    printf("%c", '_');
    printf("%c", '_');
    printf("\n");
}

// Move the ball
void move_ball() {
    ball.x += ball.dx;
    ball.y += ball.dy;
}

// Check if the ball has hit a paddle
int check_collision() {
    // Check if the ball has hit the left paddle
    if (ball.x <= paddle1.x && ball.y >= paddle1.y && ball.y <= paddle1.y + paddle1.h) {
        return 1;
    }

    // Check if the ball has hit the right paddle
    if (ball.x >= paddle2.x && ball.y >= paddle2.y && ball.y <= paddle2.y + paddle2.h) {
        return 1;
    }

    return 0;
}

// Bounce the ball off the paddle
void bounce_ball() {
    ball.dx *= -1;
    ball.dy *= -1;
}