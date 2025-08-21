//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize game variables
    int ball_x = 100;
    int ball_y = 100;
    int paddle_x = 50;
    int paddle_y = 200;
    int paddle_speed = 5;
    int ball_speed = 10;

    // Initialize AI opponent
    int ai_paddle_x = 300;
    int ai_paddle_y = 200;

    // Set up game window
    int window_width = 500;
    int window_height = 400;
    int window_x = 1000;
    int window_y = 100;

    printf("Welcome to Pong!\n");
    printf("Press any key to start.\n");
    getchar();

    // Game loop
    while (1) {
        // Clear screen
        system("cls");

        // Draw game elements
        printf("* ");
        printf("* ");
        printf("* ");
        printf("* ");
        printf("* ");
        printf("* ");
        printf("* ");
        printf("* ");
        printf("* ");

        // Draw ball
        printf("B");
        printf(" ");
        printf(" ");
        printf(" ");
        printf(" ");
        printf(" ");
        printf(" ");

        // Draw paddles
        printf("P");
        printf(" ");
        printf(" ");
        printf(" ");
        printf(" ");
        printf(" ");
        printf(" ");

        // Move ball
        if (ball_y == 0 || ball_y == window_height - 1) {
            ball_speed *= -1;
        }
        ball_x += ball_speed;
        ball_y += ball_speed;

        // Move AI opponent
        if (ball_y == window_height - 1) {
            ai_paddle_y += paddle_speed;
        }

        // Move player paddle
        if (ball_x > window_width - 1) {
            paddle_x += paddle_speed;
        }
        if (ball_x < 0) {
            paddle_x -= paddle_speed;
        }

        // Check for collision
        if (ball_x < paddle_x && ball_y < paddle_y) {
            ball_x += paddle_speed;
        } else if (ball_x > paddle_x && ball_y < paddle_y) {
            ball_x -= paddle_speed;
        } else if (ball_x < paddle_x && ball_y > paddle_y) {
            ball_y -= paddle_speed;
        } else if (ball_x > paddle_x && ball_y > paddle_y) {
            ball_y += paddle_speed;
        }

        // Draw AI opponent
        printf("A");
        printf(" ");
        printf(" ");
        printf(" ");
        printf(" ");
        printf(" ");
        printf(" ");
        printf(" ");
        printf(" ");

        // Check for game over
        if (ball_x > window_width - 1 || ball_x < 0) {
            printf("Game Over!\n");
            break;
        }
        if (ball_y > window_height - 1 || ball_y < 0) {
            printf("Game Over!\n");
            break;
        }

        // Wait for next frame
        sleep(1);
    }

    return 0;
}