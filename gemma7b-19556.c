//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: genius
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 600

int main() {
    int x_pos = WIDTH / 2;
    int y_pos = HEIGHT - 100;
    int ball_x = WIDTH / 2;
    int ball_y = HEIGHT / 2;
    int direction = 1;
    int opponent_direction = -1;

    // AI opponent logic
    int opponent_x = WIDTH / 2;
    int opponent_y = HEIGHT - 200;
    int opponent_speed = 3;

    // Game loop
    while (1) {
        // Draw the screen
        system("clear");
        printf("Press 'q' to quit\n");
        printf("Player 1 (blue) - X: %d, Y: %d\n", x_pos, y_pos);
        printf("Ball: X: %d, Y: %d\n", ball_x, ball_y);
        printf("Player 2 (red) - X: %d, Y: %d\n", opponent_x, opponent_y);

        // Move the ball
        ball_x += direction * 2;
        ball_y -= direction;

        // Check if the ball has hit a wall
        if (ball_x >= WIDTH || ball_x <= 0) {
            direction *= -1;
        }

        // Check if the ball has hit the paddle
        if (ball_y <= opponent_y && ball_y >= opponent_y - 100) {
            direction *= -1;
            opponent_direction *= -1;
        }

        // Move the opponent's paddle
        opponent_x += opponent_direction * opponent_speed;

        // Check if the opponent has hit a wall
        if (opponent_x >= WIDTH || opponent_x <= 0) {
            opponent_direction *= -1;
        }

        // Update the positions of the ball and the opponent's paddle
        x_pos = ball_x;
        y_pos = ball_y;
        opponent_x = ball_x;
        opponent_y = ball_y;

        // Pause the game
        sleep(0.05);
    }

    return 0;
}