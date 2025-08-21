//Falcon-180B DATASET v1.0 Category: Breakout Game Clone ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BLOCK_SIZE 4
#define NUM_BLOCKS (HEIGHT/BLOCK_SIZE)
#define PAD_SIZE (WIDTH - (NUM_BLOCKS * BLOCK_SIZE))
#define NUM_ROWS (HEIGHT - (NUM_BLOCKS * BLOCK_SIZE))

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

void draw_paddle(int x, int y, int width) {
    for (int i = 0; i < width; i++) {
        printf("#");
    }
}

void draw_ball(Ball ball) {
    printf("o");
}

void draw_blocks() {
    for (int i = 0; i < NUM_BLOCKS; i++) {
        printf("#");
    }
    for (int i = 0; i < PAD_SIZE; i++) {
        printf(" ");
    }
    printf("\n");
    for (int i = 0; i < NUM_ROWS; i++) {
        printf("#");
    }
}

int main() {
    srand(time(NULL));
    int score = 0;
    int lives = 3;

    Ball ball;
    ball.x = (WIDTH - BLOCK_SIZE) / 2;
    ball.y = HEIGHT - 1;
    ball.dx = 4;
    ball.dy = -4;

    char game_over = 0;

    while (!game_over) {
        system("clear");
        draw_blocks();
        draw_paddle(ball.x, ball.y, BLOCK_SIZE);
        draw_ball(ball);

        if (ball.y == 0) {
            lives--;
            ball.y = HEIGHT - 1;
            ball.dx = 4;
            ball.dy = -4;
        }

        if (lives == 0) {
            printf("\nGame Over! Your score is %d\n", score);
            game_over = 1;
        }

        if (ball.x > WIDTH - BLOCK_SIZE) {
            ball.x = WIDTH - BLOCK_SIZE;
            ball.dx = -4;
        } else if (ball.x < 0) {
            ball.x = 0;
            ball.dx = 4;
        }

        if (ball.y > HEIGHT - BLOCK_SIZE) {
            ball.dy = -4;
        } else if (ball.y < 0) {
            ball.dy = 4;
        }

        ball.x += ball.dx;
        ball.y += ball.dy;
    }

    return 0;
}