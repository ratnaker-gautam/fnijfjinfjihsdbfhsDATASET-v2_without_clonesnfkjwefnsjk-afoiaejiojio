//Falcon-180B DATASET v1.0 Category: Breakout Game Clone ; Style: thoughtful
// Breakout Game Clone

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BALL_RADIUS 1
#define PADDLE_WIDTH 5
#define PADDLE_HEIGHT 1
#define BRICK_WIDTH 10
#define BRICK_HEIGHT 1
#define NUM_BRICKS (HEIGHT - 2)
#define NUM_BALLS 1
#define DELAY 10

typedef struct {
    int x, y;
} Vector2;

void draw_rect(int x, int y, int w, int h) {
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            printf("X");
        }
        printf("\n");
    }
}

void draw_ball(Vector2 ball) {
    printf("O");
}

void draw_paddle(Vector2 paddle) {
    printf("-");
}

void draw_bricks(int bricks[HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        if (bricks[i]) {
            printf("X");
        } else {
            printf(" ");
        }
    }
}

int main() {
    srand(time(NULL));

    int bricks[HEIGHT];
    for (int i = 0; i < HEIGHT; i++) {
        bricks[i] = 1;
    }

    Vector2 ball = {WIDTH / 2, HEIGHT - 2};
    Vector2 paddle = {WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 1};
    int score = 0;

    while (1) {
        system("clear");

        if (ball.y <= 0) {
            printf("Game Over!\n");
            printf("Score: %d\n", score);
            break;
        }

        for (int i = 0; i < NUM_BRICKS; i++) {
            if (ball.y == i + 2 && ball.x >= i * BRICK_WIDTH && ball.x <= (i + 1) * BRICK_WIDTH) {
                bricks[i] = 0;
                ball.y++;
                ball.x = WIDTH / 2;
                score++;
            }
        }

        if (ball.x <= 0) {
            ball.x = 0;
            ball.y--;
        } else if (ball.x >= WIDTH - BALL_RADIUS) {
            ball.x = WIDTH - BALL_RADIUS;
            ball.y--;
        }

        for (int i = 0; i < NUM_BRICKS; i++) {
            if (bricks[i]) {
                draw_rect(i * BRICK_WIDTH, i * BRICK_HEIGHT + 1, BRICK_WIDTH, BRICK_HEIGHT);
            }
        }

        draw_ball(ball);
        draw_paddle(paddle);

        printf("Score: %d\n", score);

        usleep(DELAY * 1000);

        if (ball.y <= 0) {
            ball.y = HEIGHT - 2;
            ball.x = WIDTH / 2;
            score = 0;
        }
    }

    return 0;
}