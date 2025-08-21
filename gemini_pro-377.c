//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: cheerful
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BALL 'o'
#define PADDLE '|'
#define BRICK 'X'

// Board and ball position
char board[HEIGHT][WIDTH];
int ball_x, ball_y, ball_dx, ball_dy;

// Paddle position
int paddle_x, paddle_y;

// Score
int score;

// Initialize the game
void init_game() {
    // Clear the board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = ' ';
        }
    }

    // Place the paddle in the center
    paddle_x = WIDTH / 2;
    paddle_y = HEIGHT - 2;

    // Place the ball in the center
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;

    // Set the ball's initial direction
    ball_dx = 1;
    ball_dy = -1;

    // Set the score to 0
    score = 0;
}

// Draw the game
void draw_game() {
    // Clear the screen
    system("clear");

    // Draw the board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }

    // Draw the score
    printf("Score: %d\n", score);
}

// Update the game
void update_game() {
    // Update the ball's position
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Check if the ball hit the left or right wall
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx *= -1;
    }

    // Check if the ball hit the top wall
    if (ball_y <= 0) {
        ball_dy *= -1;
    }

    // Check if the ball hit the bottom wall
    if (ball_y >= HEIGHT - 1) {
        init_game();
    }

    // Check if the ball hit the paddle
    if (ball_x == paddle_x && ball_y == paddle_y) {
        ball_dy *= -1;
    }

    // Check if the ball hit a brick
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == BRICK && ball_x == j && ball_y == i) {
                board[i][j] = ' ';
                ball_dy *= -1;
                score++;
            }
        }
    }
}

// Get the player's input
void get_input() {
    // Get the player's input
    char input = getchar();

    // Move the paddle left or right
    if (input == 'a' && paddle_x > 0) {
        paddle_x--;
    } else if (input == 'd' && paddle_x < WIDTH - 1) {
        paddle_x++;
    }
}

// Main game loop
int main() {
    // Initialize the game
    init_game();

    // Main game loop
    while (1) {
        // Draw the game
        draw_game();

        // Get the player's input
        get_input();

        // Update the game
        update_game();
    }

    return 0;
}