//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int score1 = 0;
    int score2 = 0;
    int ball_x = 100;
    int ball_y = 100;
    int ball_dx = 2;
    int ball_dy = 2;
    int paddle1_x = 20;
    int paddle1_y = 200;
    int paddle2_x = 600;
    int paddle2_y = 200;

    while (1) {
        // Move ball
        ball_x += ball_dx;
        ball_y += ball_dy;

        // Move paddles
        if (ball_y > 600 || ball_y < 0) {
            ball_dy = -ball_dy;
        }
        if (ball_x > 600 || ball_x < 0) {
            ball_dx = -ball_dx;
        }

        // Handle collisions
        if (ball_x < paddle1_x + 10 && ball_x > paddle1_x - 10 && ball_y < paddle1_y + 30 && ball_y > paddle1_y - 30) {
            ball_dx = -ball_dx;
        }
        if (ball_x < paddle2_x + 10 && ball_x > paddle2_x - 10 && ball_y < paddle2_y + 30 && ball_y > paddle2_y - 30) {
            ball_dx = -ball_dx;
        }

        // Update scores
        if (ball_x > 600) {
            score1++;
        }
        if (ball_x < 0) {
            score2++;
        }

        // AI opponent
        int ai_x = 100;
        int ai_y = 100;
        int ai_dx = 1;
        int ai_dy = 1;
        if (score1 > score2) {
            ai_dx = -1;
        } else if (score2 > score1) {
            ai_dx = 1;
        }

        if (ball_y > ai_y + 10 && ball_y < ai_y + 30 && ball_x < ai_x + 10 && ball_x > ai_x - 10) {
            ai_y += 10;
        } else if (ball_y < ai_y - 10 && ball_y > ai_y - 30 && ball_x < ai_x + 10 && ball_x > ai_x - 10) {
            ai_y -= 10;
        }

        // Draw
        printf("Ball: (%d, %d)\n", ball_x, ball_y);
        printf("Score1: %d\n", score1);
        printf("Score2: %d\n", score2);
        printf("Paddle1: (%d, %d)\n", paddle1_x, paddle1_y);
        printf("Paddle2: (%d, %d)\n", paddle2_x, paddle2_y);
        printf("AI: (%d, %d)\n", ai_x, ai_y);
        printf("Press enter to continue...");
        getchar();
    }

    return 0;
}