//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

void draw_paddle(int x, int y, int w, int h, char c) {
    printf("+-----+-----+");
    printf("|     |     |");
    printf("|     |     |");
    printf("|     |     |");
    printf("|     %c     |", c);
    printf("|     |     |");
    printf("|     |     |");
    printf("|     |     |");
    printf("+-----+-----+\n");
}

void draw_paddle2(int x, int y, int w, int h, char c) {
    printf("+-----+-----+");
    printf("|     |     |");
    printf("|     |     |");
    printf("|     |     |");
    printf("|     %c     |", c);
    printf("|     |     |");
    printf("|     |     |");
    printf("|     |     |");
    printf("+-----+-----+\n");
}

void move_paddle(int paddle_x, int paddle_y, int paddle_w, int paddle_h, int x, int y, int dx, int dy, int dt) {
    if (paddle_x + paddle_w > x && paddle_y + paddle_h > y) {
        paddle_x += dx;
    } else if (paddle_x + paddle_w < x && paddle_y + paddle_h > y) {
        paddle_x -= dx;
    } else if (paddle_x + paddle_w > x && paddle_y + paddle_h < y) {
        paddle_y -= dy;
    } else if (paddle_x + paddle_w < x && paddle_y + paddle_h < y) {
        paddle_y += dy;
    }
}

int main() {
    int x_pos = 500;
    int y_pos = 400;
    int paddle_x = 50;
    int paddle_y = 50;
    int paddle_w = 10;
    int paddle_h = 100;
    int ball_x = 100;
    int ball_y = 200;
    int ball_r = 10;
    int speed = 2;
    int score1 = 0;
    int score2 = 0;
    int dt = 1000 / 60;
    int paddle_dir = 1;
    int game_on = 1;

    int player1_score = 0;
    int player2_score = 0;

    int player1_paddle_y = 400;
    int player2_paddle_y = 400;
    int player1_paddle_x = 500;
    int player2_paddle_x = 500;

    char player1_paddle = 'p';
    char player2_paddle = 'p';

    while (game_on) {
        // Player 1
        draw_paddle(paddle_x, paddle_y, paddle_w, paddle_h, player1_paddle);
        move_paddle(player1_paddle_x, player1_paddle_y, paddle_w, paddle_h, ball_x, ball_y, speed, 0, dt);
        move_paddle(player1_paddle_x, player1_paddle_y, paddle_w, paddle_h, ball_x, ball_y, speed, 1, dt);
        move_paddle(player1_paddle_x, player1_paddle_y, paddle_w, paddle_h, ball_x, ball_y, speed, 0, dt);
        move_paddle(player1_paddle_x, player1_paddle_y, paddle_w, paddle_h, ball_x, ball_y, speed, 1, dt);

        // Player 2
        draw_paddle2(player2_paddle_x, player2_paddle_y, paddle_w, paddle_h, player2_paddle);
        move_paddle(player2_paddle_x, player2_paddle_y, paddle_w, paddle_h, ball_x, ball_y, -speed, 0, dt);
        move_paddle(player2_paddle_x, player2_paddle_y, paddle_w, paddle_h, ball_x, ball_y, -speed, 1, dt);
        move_paddle(player2_paddle_x, player2_paddle_y, paddle_w, paddle_h, ball_x, ball_y, -speed, 0, dt);
        move_paddle(player2_paddle_x, player2_paddle_y, paddle_w, paddle_h, ball_x, ball_y, -speed, 1, dt);

        if (ball_x > 600 || ball_x < 0) {
            ball_x = 100;
            ball_y = 200;
            player1_score++;
            printf("Player 1 Score: %d\n", player1_score);
        }

        if (ball_x < 0 && ball_y > paddle_y && ball_y < paddle_y + paddle_h) {
            ball_x = 100;
            ball_y = 200;
            player2_score++;
            printf("Player 2 Score: %d\n", player2_score);
        }

        if (player1_score == 3 || player2_score == 3) {
            game_on = 0;
        }

        printf("X: %d, Y: %d\n", ball_x, ball_y);
        printf("Paddle1: %c\n", player1_paddle);
        printf("Paddle2: %c\n", player2_paddle);
        printf("Score1: %d, Score2: %d\n", player1_score, player2_score);
    }
    return 0;
}