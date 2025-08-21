//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 10
#define MAX_HEIGHT 20

#define PADDLE_WIDTH 8
#define PADDLE_HEIGHT 100

#define BALL_SIZE 10

void draw_paddle(int x, int y, int w, int h) {
    for (int i = x; i < x + w; i++) {
        for (int j = y; j < y + h; j++) {
            printf("%c ", '*');
        }
        printf("\n");
    }
}

void draw_ball(int x, int y) {
    printf("%c ", 'O');
    printf("  ");
    printf("%c ", 'O');
    printf("\n");
    printf("  %c ", 'O');
    printf("  ");
    printf("  %c ", 'O');
    printf("\n");
}

int main() {
    int x_paddle_1 = 0;
    int y_paddle_1 = MAX_HEIGHT - PADDLE_HEIGHT;
    int x_paddle_2 = MAX_WIDTH - PADDLE_WIDTH - 1;
    int y_paddle_2 = MAX_HEIGHT - PADDLE_HEIGHT;
    int x_ball = MAX_WIDTH / 2;
    int y_ball = MAX_HEIGHT / 2;

    int direction_ball = 1;
    int direction_paddle_1 = 0;
    int direction_paddle_2 = 0;

    char game_over = 0;

    while (!game_over) {
        draw_paddle(x_paddle_1, y_paddle_1, PADDLE_WIDTH, PADDLE_HEIGHT);
        draw_paddle(x_paddle_2, y_paddle_2, PADDLE_WIDTH, PADDLE_HEIGHT);
        draw_ball(x_ball, y_ball);

        if (x_ball >= MAX_WIDTH - BALL_SIZE || x_ball <= 0) {
            direction_ball *= -1;
        }

        if (y_ball >= MAX_HEIGHT - BALL_SIZE || y_ball <= 0) {
            direction_ball *= -1;
        }

        x_ball += direction_ball * 2;
        y_ball += direction_paddle_1 * 2;

        if (x_ball == x_paddle_1 && y_ball == y_paddle_1) {
            direction_paddle_1 *= -1;
        }

        if (x_ball == x_paddle_2 && y_ball == y_paddle_2) {
            direction_paddle_2 *= -1;
        }

        printf("\n");
        sleep(1);
    }

    return 0;
}