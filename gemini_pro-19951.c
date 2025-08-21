//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    // Initialize the game state
    int ball_x = WIDTH / 2;
    int ball_y = HEIGHT / 2;
    int ball_dx = 1;
    int ball_dy = 1;

    int player_x = 10;
    int player_y = HEIGHT / 2;

    int ai_x = WIDTH - 10;
    int ai_y = HEIGHT / 2;

    int score_player = 0;
    int score_ai = 0;

    // Initialize the random number generator
    srand(time(NULL));

    // Main game loop
    while (1) {
        // Update the ball's position
        ball_x += ball_dx;
        ball_y += ball_dy;

        // Check if the ball has hit the left or right wall
        if (ball_x <= 0 || ball_x >= WIDTH) {
            ball_dx *= -1;
        }

        // Check if the ball has hit the top or bottom wall
        if (ball_y <= 0 || ball_y >= HEIGHT) {
            ball_dy *= -1;
        }

        // Check if the ball has hit the player's paddle
        if (ball_x <= player_x + 1 && ball_y >= player_y && ball_y <= player_y + 4) {
            ball_dx *= -1;
        }

        // Check if the ball has hit the AI's paddle
        if (ball_x >= ai_x - 1 && ball_y >= ai_y && ball_y <= ai_y + 4) {
            ball_dx *= -1;
        }

        // Check if the player has scored a point
        if (ball_x <= 0) {
            score_player++;
            ball_x = WIDTH / 2;
            ball_y = HEIGHT / 2;
            ball_dx = 1;
            ball_dy = 1;
        }

        // Check if the AI has scored a point
        if (ball_x >= WIDTH) {
            score_ai++;
            ball_x = WIDTH / 2;
            ball_y = HEIGHT / 2;
            ball_dx = -1;
            ball_dy = 1;
        }

        // Update the AI's paddle position
        if (ball_y > ai_y + 2) {
            ai_y++;
        } else if (ball_y < ai_y - 2) {
            ai_y--;
        }

        // Draw the game state
        system("clear");
        for (int i = 0; i < WIDTH; i++) {
            printf("#");
        }
        printf("\n");
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (j == player_x && i >= player_y && i <= player_y + 4) {
                    printf("|");
                } else if (j == ai_x && i >= ai_y && i <= ai_y + 4) {
                    printf("|");
                } else if (j == ball_x && i == ball_y) {
                    printf("O");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        for (int i = 0; i < WIDTH; i++) {
            printf("#");
        }
        printf("\n");
        printf("Player: %d\nAI: %d\n", score_player, score_ai);

        // Sleep for a short period of time
        usleep(100000);
    }

    return 0;
}