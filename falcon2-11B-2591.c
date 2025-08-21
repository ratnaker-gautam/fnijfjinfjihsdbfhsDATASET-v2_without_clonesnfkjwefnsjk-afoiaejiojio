//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initializing variables
    int width = 640;
    int height = 480;
    int ball_x = 320;
    int ball_y = 240;
    int player_x = 10;
    int player_y = 10;
    int player_score = 0;
    int ai_score = 0;
    int paddle_x = 320;
    int paddle_y = 320;

    // Game loop
    while (1) {
        // Drawing the game
        printf("AI Pong Game\n");
        printf("-------------------\n");
        printf("Score: %d - %d\n", player_score, ai_score);
        printf("-------------------\n");

        // Drawing paddles
        printf("Paddle (AI): ( %d, %d)\n", paddle_x, paddle_y);
        printf("Paddle (Player): ( %d, %d)\n", player_x, player_y);

        // Drawing ball
        printf("Ball: ( %d, %d)\n", ball_x, ball_y);

        // Drawing lines
        printf("-------------------\n");

        // Game logic (AI movement)
        if (ball_y > paddle_y) {
            paddle_y -= 1;
        } else if (ball_y < paddle_y) {
            paddle_y += 1;
        }

        // Game logic (Player movement)
        printf("Player's paddle: ( %d, %d)\n", player_x, player_y);
        printf("AI's paddle: ( %d, %d)\n", paddle_x, paddle_y);

        // Moving ball
        if (ball_x > width) {
            ball_x = -1;
            player_score += 1;
            printf("Player: +1\n");
        } else if (ball_x < -1) {
            ball_x = width;
            ai_score += 1;
            printf("AI: +1\n");
        } else {
            ball_y += 1;
        }

        // Drawing ball
        printf("Ball: ( %d, %d)\n", ball_x, ball_y);

        // Drawing lines
        printf("-------------------\n");

        // Waiting
        sleep(1);
    }

    return 0;
}