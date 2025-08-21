//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

const int WIDTH = 800;
const int HEIGHT = 600;
const int BALL_RADIUS = 10;
const int PADDLE_WIDTH = 80;
const int PADDLE_HEIGHT = 15;
const int PADDLE_SPEED = 10;

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
    int r;
} Ball;

typedef struct {
    int x;
    int y;
    int w;
    int h;
} Paddle;

Ball ball;
Paddle paddle;

void init_game() {
    srand(time(NULL));
    ball.x = rand() % (WIDTH - BALL_RADIUS) + BALL_RADIUS;
    ball.y = rand() % (HEIGHT - BALL_RADIUS) + BALL_RADIUS;
    ball.dx = 0;
    ball.dy = 0;
    ball.r = BALL_RADIUS;

    paddle.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = HEIGHT - PADDLE_HEIGHT - PADDLE_SPEED;
    paddle.w = PADDLE_WIDTH;
    paddle.h = PADDLE_HEIGHT;
}

void draw_game() {
    printf("Breakout Game Clone\n");
    printf("Press any key to start...\n");
    getchar();

    init_game();

    while (1) {
        if (ball.x + ball.r >= WIDTH || ball.x - ball.r <= 0) {
            ball.dx = -ball.dx;
        }
        if (ball.y + ball.r >= HEIGHT || ball.y - ball.r <= 0) {
            ball.dy = -ball.dy;
        }
        ball.x += ball.dx;
        ball.y += ball.dy;

        if (ball.x >= WIDTH || ball.x <= 0) {
            ball.x = (rand() % (WIDTH - BALL_RADIUS) + BALL_RADIUS);
            ball.dx = rand() % (2 * BALL_RADIUS) - BALL_RADIUS;
        }
        if (ball.y >= HEIGHT || ball.y <= 0) {
            ball.y = (rand() % (HEIGHT - BALL_RADIUS) + BALL_RADIUS);
            ball.dy = rand() % (2 * BALL_RADIUS) - BALL_RADIUS;
        }

        if (paddle.x + paddle.w / 2 + PADDLE_SPEED >= ball.x && paddle.x - paddle.w / 2 - PADDLE_SPEED <= ball.x + ball.r && paddle.y >= ball.y && paddle.y <= ball.y + ball.r) {
            ball.dy = -ball.dy;
        }

        if (ball.x < 0) {
            ball.x = (rand() % (WIDTH - BALL_RADIUS) + BALL_RADIUS);
            ball.dx = rand() % (2 * BALL_RADIUS) - BALL_RADIUS;
        }
        if (ball.y < 0) {
            ball.y = (rand() % (HEIGHT - BALL_RADIUS) + BALL_RADIUS);
            ball.dy = rand() % (2 * BALL_RADIUS) - BALL_RADIUS;
        }

        printf("\033[2J"); // clear the screen
        printf("\033[1;1H"); // move cursor to top-left corner
        printf("Score: %d\n", ++ball.r); // increment ball's radius
        printf("Press any key to continue...\n");
        getchar();

        draw_line(WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - PADDLE_HEIGHT, PADDLE_WIDTH, PADDLE_HEIGHT); // draw paddle
        draw_line(ball.x - ball.r, ball.y - ball.r, 2 * BALL_RADIUS, 2 * BALL_RADIUS); // draw ball
        printf("\033[0J"); // move cursor to previous position
    }
}

void draw_line(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int d = abs(dx) + abs(dy);
    int x = x1;
    int y = y1;
    int step = 2;

    while (d--) {
        if (dx < 0) {
            x += step;
        } else {
            y += step;
        }
        if (y1 < y2) {
            if (x1 < x2) {
                printf(" ");
            } else {
                printf("#");
            }
        } else {
            if (x1 < x2) {
                printf("#");
            } else {
                printf(" ");
            }
        }
    }
    printf("\n");
}

int main() {
    draw_game();
    return 0;
}