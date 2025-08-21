//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 600
#define HEIGHT 400
#define BALL_RADIUS 20
#define PADDLE_WIDTH 50
#define PADDLE_HEIGHT 100
#define FPS 60

void draw_paddle(int x, int y, int color);
void draw_ball(int x, int y, int color);
void update_ball(int x, int y, int speed_x, int speed_y);
void update_paddle(int x, int y, int speed_x);
void update_score(int score1, int score2);
void draw_window();

int main() {
    srand(time(NULL));

    int score1 = 0;
    int score2 = 0;

    int ball_x = (WIDTH / 2) - BALL_RADIUS;
    int ball_y = (HEIGHT / 2) - BALL_RADIUS;
    int ball_speed_x = (rand() % 2)? 1 : -1;
    int ball_speed_y = (rand() % 2)? 1 : -1;

    int paddle_x = WIDTH / 2 - PADDLE_WIDTH / 2;
    int paddle_y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    int paddle_speed_x = 0;

    while (1) {
        update_ball(ball_x, ball_y, ball_speed_x, ball_speed_y);
        update_paddle(paddle_x, paddle_y, paddle_speed_x);

        draw_window();
        update_score(score1, score2);

        if (ball_y <= 0 || ball_y >= HEIGHT || ball_x <= 0 || ball_x >= WIDTH) {
            if (ball_y <= 0) {
                ball_y = HEIGHT - BALL_RADIUS;
                ball_speed_y = -1 * ball_speed_y;
            }
            else if (ball_y >= HEIGHT) {
                ball_y = BALL_RADIUS;
                ball_speed_y = -1 * ball_speed_y;
            }
            else if (ball_x <= 0) {
                ball_x = BALL_RADIUS;
                ball_speed_x = -1 * ball_speed_x;
            }
            else if (ball_x >= WIDTH) {
                ball_x = WIDTH - BALL_RADIUS;
                ball_speed_x = -1 * ball_speed_x;
            }
        }

        if (ball_x <= PADDLE_WIDTH / 2 + BALL_RADIUS && ball_y <= PADDLE_HEIGHT / 2 + BALL_RADIUS && ball_x >= PADDLE_WIDTH / 2 - BALL_RADIUS && ball_y >= PADDLE_HEIGHT / 2 - BALL_RADIUS) {
            ball_speed_x = -1 * ball_speed_x;
            ball_speed_y = -1 * ball_speed_y;
        }

        if (score1 >= 5) {
            printf("Player 1 wins!\n");
            break;
        }
        else if (score2 >= 5) {
            printf("Player 2 wins!\n");
            break;
        }
    }

    return 0;
}

void draw_paddle(int x, int y, int color) {
    printf("\x1b[38;2;%d;%d;%dmm", 0, y, color);
    printf("\x1b[48;2;%d;%d;%dmm", x, y, color);
    printf("\x1b[0m");
}

void draw_ball(int x, int y, int color) {
    printf("\x1b[38;2;%d;%d;%dmm", 0, y, color);
    printf("\x1b[48;2;%d;%d;%dmm", x, y, color);
    printf("\x1b[0m");
}

void update_ball(int x, int y, int speed_x, int speed_y) {
    x += speed_x;
    y += speed_y;
}

void update_paddle(int x, int y, int speed_x) {
    x += speed_x;
}

void update_score(int score1, int score2) {
    printf("Player 1: %d\n", score1);
    printf("Player 2: %d\n", score2);
}

void draw_window() {
    printf("Breakout Game Clone\n");
    printf("Press any key to exit\n");
    printf("Player 1 Score: 0\n");
    printf("Player 2 Score: 0\n");
}