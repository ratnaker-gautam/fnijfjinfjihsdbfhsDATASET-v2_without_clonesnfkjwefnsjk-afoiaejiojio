//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 600
#define HEIGHT 400
#define BALL_RADIUS 10
#define PADDLE_WIDTH 60
#define PADDLE_HEIGHT 10
#define WALL_HEIGHT 10
#define WALL_WIDTH WIDTH

int main(void) {
    srand(time(NULL));
    int x = (rand() % (WIDTH - BALL_RADIUS + 1)) + BALL_RADIUS;
    int y = (rand() % (HEIGHT - BALL_RADIUS + 1)) + BALL_RADIUS;
    int paddle_x = (WIDTH / 2) - (PADDLE_WIDTH / 2);
    int paddle_y = HEIGHT - PADDLE_HEIGHT - 5;

    printf("Ball position: (%d, %d)\n", x, y);
    printf("Paddle position: (%d, %d)\n", paddle_x, paddle_y);

    while (1) {
        printf("Enter 'q' to quit.\n");
        int key = getchar();
        if (key == 'q') {
            break;
        }

        if (key == 'w') {
            paddle_y -= 10;
        } else if (key =='s') {
            paddle_y += 10;
        }

        if (x >= (WIDTH - BALL_RADIUS + 1) || x < BALL_RADIUS || y >= (HEIGHT - BALL_RADIUS + 1) || y < BALL_RADIUS) {
            printf("Game Over!\n");
            break;
        }

        if (x < paddle_x && y < paddle_y + PADDLE_HEIGHT && x + BALL_RADIUS > paddle_x && y + BALL_RADIUS > paddle_y) {
            x = (rand() % (WIDTH - BALL_RADIUS + 1)) + BALL_RADIUS;
            y = (rand() % (HEIGHT - BALL_RADIUS + 1)) + BALL_RADIUS;
        }

        printf("Ball position: (%d, %d)\n", x, y);
        printf("Paddle position: (%d, %d)\n", paddle_x, paddle_y);
    }

    return 0;
}