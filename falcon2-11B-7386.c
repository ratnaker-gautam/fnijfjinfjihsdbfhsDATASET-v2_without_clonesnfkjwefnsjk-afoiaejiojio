//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>
#define SCORE_THRESHOLD 5
int main() {
    // Create the paddles
    int paddle_width = 10;
    int paddle_height = 80;
    int paddle_x = 10;
    int paddle_y = 10;
    int paddle_score = 0;
    int paddle_direction = 1; // 1 = right, -1 = left
    bool game_over = false;
    srand(time(NULL)); // Seed the random number generator

    // Create the ball
    int ball_x = 10;
    int ball_y = 10;
    int ball_speed_x = 2;
    int ball_speed_y = 2;

    // Game loop
    while (!game_over) {
        // Update the ball's position
        ball_x += ball_speed_x;
        ball_y += ball_speed_y;

        // Check for ball collision with the paddles
        if (ball_x <= paddle_x + paddle_width && ball_x >= paddle_x) {
            if (ball_y <= paddle_y + paddle_height && ball_y >= paddle_y - paddle_height) {
                ball_speed_x = -ball_speed_x; // Reflect the ball off the paddle
            }
        }

        // Check for ball collision with the top or bottom of the screen
        if (ball_x <= 0 || ball_x >= 800) {
            ball_speed_x = -ball_speed_x; // Reflect the ball off the top or bottom of the screen
        }
        if (ball_y <= 0 || ball_y >= 600) {
            ball_speed_y = -ball_speed_y; // Reflect the ball off the top or bottom of the screen
        }

        // Check for ball collision with the opponent's paddle
        if (ball_x <= 800 - paddle_width && ball_x >= 800 - paddle_width && ball_y <= paddle_y + paddle_height && ball_y >= paddle_y) {
            ball_speed_x = -ball_speed_x; // Reflect the ball off the opponent's paddle
            paddle_score++; // Increase the opponent's score
            if (paddle_score >= SCORE_THRESHOLD) {
                game_over = true; // Game over!
            }
        }

        // Check for ball collision with the player's paddle
        if (ball_x <= paddle_x && ball_x >= paddle_x + paddle_width && ball_y <= paddle_y + paddle_height && ball_y >= paddle_y) {
            ball_speed_y = -ball_speed_y; // Reflect the ball off the player's paddle
            paddle_score++; // Increase the player's score
            if (paddle_score >= SCORE_THRESHOLD) {
                game_over = true; // Game over!
            }
        }

        // Move the paddles based on their direction and the ball's position
        if (paddle_direction == 1) {
            paddle_y += 1;
        } else {
            paddle_y -= 1;
        }

        // Check if the paddles hit the top or bottom of the screen
        if (paddle_y <= 0) {
            paddle_direction = -paddle_direction; // Reverse the paddle's direction
        }
        if (paddle_y >= 600) {
            paddle_direction = -paddle_direction; // Reverse the paddle's direction
        }

        // Draw the paddles
        printf("paddle_x=%d paddle_y=%d\n", paddle_x, paddle_y);
        printf("paddle_score=%d paddle_direction=%d\n", paddle_score, paddle_direction);
        printf("ball_x=%d ball_y=%d ball_speed_x=%d ball_speed_y=%d\n", ball_x, ball_y, ball_speed_x, ball_speed_y);

        // Sleep for 50 milliseconds to limit the frame rate
        sleep(0.05);
    }

    // Game over!
    printf("Game over! Player score: %d\n", paddle_score);
    return 0;
}