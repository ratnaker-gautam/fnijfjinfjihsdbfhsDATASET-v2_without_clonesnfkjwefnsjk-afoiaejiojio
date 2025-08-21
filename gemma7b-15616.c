//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PADDLE_Y 50
#define PADDLE_WIDTH 10
#define BALL_RADIUS 5

void draw_paddle(int x, int y) {
    for (int i = x - PADDLE_WIDTH / 2; i <= x + PADDLE_WIDTH / 2; i++) {
        for (int j = y; j <= y + MAX_PADDLE_Y; j++) {
            printf("%c", '*');
        }
        printf("\n");
    }
}

void draw_ball(int x, int y) {
    printf("%c", '*');
    printf("(");
    printf("%d", x);
    printf(", ");
    printf("%d", y);
    printf(")");
    printf("\n");
}

int main() {
    int player_x = MAX_PADDLE_Y / 2;
    int player_y = MAX_PADDLE_Y - 1;
    int ball_x = MAX_PADDLE_Y / 2;
    int ball_y = 0;
    int direction = 1;

    srand(time(NULL));

    while (1) {
        draw_paddle(player_x, player_y);
        draw_ball(ball_x, ball_y);

        if (ball_y >= MAX_PADDLE_Y - 1) {
            direction = -1;
        } else if (ball_y <= 0) {
            direction = 1;
        }

        ball_y += direction;

        if (ball_x == player_x) {
            if (ball_y == player_y) {
                direction = -1;
            }
        } else if (ball_x + BALL_RADIUS >= player_x) {
            direction = -1;
        } else if (ball_x - BALL_RADIUS <= player_x) {
            direction = 1;
        }

        sleep(0.05);
    }

    return 0;
}