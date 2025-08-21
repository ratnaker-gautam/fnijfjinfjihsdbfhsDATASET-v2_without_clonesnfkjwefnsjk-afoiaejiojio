//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

int main(int argc, char *argv[]) {
    int paddle_x, paddle_y, paddle_speed;
    int ball_x, ball_y, ball_speed;
    int opponent_score = 0;
    int player_score = 0;

    srand(time(NULL));

    paddle_x = (WIDTH/2) - 20;
    paddle_y = HEIGHT/2;
    paddle_speed = 5;

    ball_x = (WIDTH/2) - 10;
    ball_y = HEIGHT/2;
    ball_speed = 5;

    while(1) {
        printf("Paddle x: %d, y: %d, speed: %d\n", paddle_x, paddle_y, paddle_speed);
        printf("Ball x: %d, y: %d, speed: %d\n", ball_x, ball_y, ball_speed);

        printf("Opponent score: %d, Player score: %d\n", opponent_score, player_score);

        if (ball_y >= WIDTH - 10 || ball_y <= 10) {
            ball_speed = -ball_speed;
        }
        if (paddle_y + paddle_speed >= HEIGHT - 20 || paddle_y + paddle_speed <= 20) {
            paddle_speed = -paddle_speed;
        }

        if (ball_x >= WIDTH - 10 || ball_x <= 10) {
            ball_speed = -ball_speed;
            ball_y = HEIGHT/2;
        }
        if (ball_x >= WIDTH/2 - 10 || ball_x <= WIDTH/2 + 10) {
            ball_speed = -ball_speed;
            if (ball_y > paddle_y && ball_y < paddle_y + paddle_speed) {
                ball_y = HEIGHT/2;
                ball_speed = -ball_speed;
                opponent_score++;
            }
        }

        if (paddle_y + paddle_speed >= ball_y && paddle_y + paddle_speed <= ball_y + 10) {
            ball_speed = -ball_speed;
            ball_y = HEIGHT/2;
            if (ball_x > paddle_x && ball_x < paddle_x + 10) {
                ball_x = WIDTH/2;
                player_score++;
            }
        }

        if (player_score >= 3) {
            printf("Player wins!\n");
            break;
        }
        if (opponent_score >= 3) {
            printf("Opponent wins!\n");
            break;
        }

        usleep(10000);
    }
    return 0;
}