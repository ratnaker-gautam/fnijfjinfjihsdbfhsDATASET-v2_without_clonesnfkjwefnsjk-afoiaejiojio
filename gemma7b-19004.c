//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20

// Player 1 (left) paddle position
int paddle1_y = HEIGHT / 2 - 10;

// Player 2 (right) paddle position
int paddle2_y = HEIGHT / 2 - 10;

// Ball position
int ball_x = WIDTH / 2;
int ball_y = HEIGHT / 2;

// Ball speed
int ball_dx = 1;
int ball_dy = 1;

// AI opponent difficulty
int ai_difficulty = 3;

// Game loop flag
int game_on = 1;

void draw_screen() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == ball_x && y == ball_y) {
                printf("o ");
            } else if (x == 0 && y == paddle1_y) {
                printf("P ");
            } else if (x == WIDTH - 1 && y == paddle2_y) {
                printf("P ");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_paddle1() {
    if (ball_y < paddle1_y) {
        paddle1_y--;
    } else if (ball_y > paddle1_y) {
        paddle1_y++;
    }
}

void move_paddle2() {
    if (ball_y < paddle2_y) {
        paddle2_y--;
    } else if (ball_y > paddle2_y) {
        paddle2_y++;
    }
}

void move_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    if (ball_x >= WIDTH - 1) {
        ball_dx *= -1;
    } else if (ball_x <= 0) {
        ball_dx *= -1;
    }

    if (ball_y >= HEIGHT - 1) {
        ball_dy *= -1;
    } else if (ball_y <= 0) {
        ball_dy *= -1;
    }
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Game loop
    while (game_on) {
        draw_screen();
        move_paddle1();
        move_paddle2();
        move_ball();

        // Check if ball has hit a paddle or the edge of the screen
        if (ball_x == WIDTH - 1 && paddle2_y == ball_y) {
            // Player 2 wins
            game_on = 0;
        } else if (ball_x == 0 && paddle1_y == ball_y) {
            // Player 1 wins
            game_on = 0;
        }
    }

    // Game over message
    draw_screen();
    printf("Game Over!");

    return 0;
}