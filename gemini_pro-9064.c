//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: single-threaded
#include <stdlib.h>
#include <stdio.h>
#include <termios.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25
#define PADDLE_WIDTH 10
#define BALL_SIZE 2

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
    int width;
} Paddle;

static char screen[HEIGHT][WIDTH];
static Ball ball;
static Paddle paddle;
static int score;

static void init_screen() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }
}

static void init_ball() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = 1;
    ball.dy = 1;
}

static void init_paddle() {
    paddle.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = HEIGHT - 2;
    paddle.width = PADDLE_WIDTH;
}

static void draw_screen() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(screen[y][x]);
        }
        putchar('\n');
    }
}

static void update_ball() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        ball.dx = -ball.dx;
    }
    if (ball.y <= 0) {
        ball.dy = -ball.dy;
    }
    if (ball.y >= HEIGHT - 1) {
        init_ball();
        score = 0;
    }

    if (ball.x >= paddle.x && ball.x <= paddle.x + paddle.width && ball.y == paddle.y - 1) {
        ball.dy = -ball.dy;
        score++;
    }
}

static void update_paddle(int dx) {
    paddle.x += dx;

    if (paddle.x < 0) {
        paddle.x = 0;
    } else if (paddle.x > WIDTH - paddle.width) {
        paddle.x = WIDTH - paddle.width;
    }
}

static void game_loop() {
    char ch;

    while (1) {
        init_screen();

        draw_screen();

        screen[ball.y][ball.x] = 'o';
        for (int i = 0; i < paddle.width; i++) {
            screen[paddle.y][paddle.x + i] = '=';
        }

        printf("Score: %d\n", score);

        if (read(0, &ch, 1) == 1) {
            switch (ch) {
                case 'a':
                    update_paddle(-1);
                    break;
                case 'd':
                    update_paddle(1);
                    break;
                case 'q':
                    exit(0);
                    break;
            }
        }

        update_ball();

        usleep(10000);
    }
}

int main() {
    struct termios oldt, newt;

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);

    init_ball();
    init_paddle();
    game_loop();

    tcsetattr(0, TCSANOW, &oldt);

    return 0;
}