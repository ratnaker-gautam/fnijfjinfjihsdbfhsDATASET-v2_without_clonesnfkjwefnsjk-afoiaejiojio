//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20
#define PADDLE_WIDTH 4
#define BALL_WIDTH 2

// Player's paddle
int paddle_x = WIDTH / 2 - PADDLE_WIDTH / 2;

// Ball's position
int ball_x = WIDTH / 2 - BALL_WIDTH / 2;
int ball_y = HEIGHT / 2 - BALL_WIDTH / 2;

// Ball's velocity
int ball_vx = 1;
int ball_vy = 1;

// AI opponent's paddle
int ai_paddle_x = 0;

// Game state
int game_over = 0;

// Function to draw the game board
void draw_board() {
    for (int i = 0; i < WIDTH; i++) {
        printf("+");
    }
    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        printf("|");
        for (int j = 0; j < WIDTH; j++) {
            if (j == paddle_x && (i >= HEIGHT / 2 - PADDLE_WIDTH / 2 && i < HEIGHT / 2 + PADDLE_WIDTH / 2)) {
                printf("=");
            } else if (j == ai_paddle_x && (i >= HEIGHT / 2 - PADDLE_WIDTH / 2 && i < HEIGHT / 2 + PADDLE_WIDTH / 2)) {
                printf("=");
            } else if (j == ball_x && i == ball_y) {
                printf("o");
            } else {
                printf(" ");
            }
        }
        printf("|\n");
    }

    for (int i = 0; i < WIDTH; i++) {
        printf("+");
    }
    printf("\n\n");
}

// Function to update the game state
void update_game() {
    // Move the ball
    ball_x += ball_vx;
    ball_y += ball_vy;

    // Check if the ball has hit a wall
    if (ball_x <= 0 || ball_x >= WIDTH - BALL_WIDTH) {
        ball_vx *= -1;
    }
    if (ball_y <= 0 || ball_y >= HEIGHT - BALL_WIDTH) {
        ball_vy *= -1;
    }

    // Check if the ball has hit a paddle
    if (ball_x == paddle_x && (ball_y >= HEIGHT / 2 - PADDLE_WIDTH / 2 && ball_y < HEIGHT / 2 + PADDLE_WIDTH / 2)) {
        ball_vx *= -1;
    }
    if (ball_x == ai_paddle_x && (ball_y >= HEIGHT / 2 - PADDLE_WIDTH / 2 && ball_y < HEIGHT / 2 + PADDLE_WIDTH / 2)) {
        ball_vx *= -1;
    }

    // Check if a player has scored
    if (ball_x < 0) {
        ai_paddle_x = WIDTH / 2 - PADDLE_WIDTH / 2;
        ball_x = WIDTH / 2 - BALL_WIDTH / 2;
        ball_y = HEIGHT / 2 - BALL_WIDTH / 2;
        ball_vx = 1;
        ball_vy = 1;
    } else if (ball_x > WIDTH - BALL_WIDTH) {
        paddle_x = WIDTH / 2 - PADDLE_WIDTH / 2;
        ball_x = WIDTH / 2 - BALL_WIDTH / 2;
        ball_y = HEIGHT / 2 - BALL_WIDTH / 2;
        ball_vx = -1;
        ball_vy = 1;
    }

    // Move the AI opponent's paddle
    if (ball_x > WIDTH / 2) {
        if (ai_paddle_x < ball_x - PADDLE_WIDTH / 2) {
            ai_paddle_x++;
        } else if (ai_paddle_x > ball_x - PADDLE_WIDTH / 2) {
            ai_paddle_x--;
        }
    }
}

// Function to get the player's input
void get_input() {
    char c = getchar();

    if (c == 'a' && paddle_x > 0) {
        paddle_x--;
    } else if (c == 'd' && paddle_x < WIDTH - PADDLE_WIDTH) {
        paddle_x++;
    }
}

// Main game loop
int main() {
    srand(time(NULL));

    while (!game_over) {
        draw_board();
        update_game();
        get_input();
    }

    return 0;
}