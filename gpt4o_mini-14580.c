//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <math.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 8
#define DELAY 30000

char screen[HEIGHT][WIDTH];

struct Ball {
    int x, y;
    int dir_x, dir_y;
};

struct Paddle {
    int x;
};

struct Brick {
    int x, y;
    int active;
};

void init_bricks(struct Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].x = j * 5 + 2; // gap of 2 spaces for each brick
            bricks[i][j].y = i + 2; // start from row 2
            bricks[i][j].active = 1; // brick is active
        }
    }
}

void draw_screen(struct Paddle paddle, struct Ball ball, struct Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }

    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        screen[HEIGHT - 1][paddle.x + i] = '#';
    }

    // Draw ball
    screen[ball.y][ball.x] = 'O';

    // Draw bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].active) {
                screen[bricks[i][j].y][bricks[i][j].x] = '*';
            }
        }
    }

    // Print the screen
    printf("\033[H\033[J"); // ANSI escape sequence to clear the console
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int res;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    res = read(STDIN_FILENO, &ch, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    return (res == 1) ? ch : 0;
}

void update_ball(struct Ball *ball, struct Paddle paddle, struct Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    ball->x += ball->dir_x;
    ball->y += ball->dir_y;

    // Ball collision with walls
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->dir_x *= -1;
    }
    if (ball->y <= 0) {
        ball->dir_y *= -1;
    }
    
    // Ball collision with paddle
    if (ball->y == HEIGHT - 1 && ball->x >= paddle.x && ball->x <= paddle.x + PADDLE_WIDTH - 1) {
        ball->dir_y *= -1;
    }

    // Ball collision with bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].active) {
                if (ball->x == bricks[i][j].x && ball->y == bricks[i][j].y) {
                    bricks[i][j].active = 0; // deactivate brick
                    ball->dir_y *= -1; // bounce back
                }
            }
        }
    }
}

int main() {
    struct Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2};
    struct Ball ball = {WIDTH / 2, HEIGHT - 2, 1, -1};
    struct Brick bricks[BRICK_ROWS][BRICK_COLS];
    
    init_bricks(bricks);
    
    while (1) {
        if (kbhit() == 'a' && paddle.x > 0) {
            paddle.x -= 2; // move left
        }
        if (kbhit() == 'd' && paddle.x < WIDTH - PADDLE_WIDTH) {
            paddle.x += 2; // move right
        }

        update_ball(&ball, paddle, bricks);
        draw_screen(paddle, ball, bricks);
        usleep(DELAY);
    }

    return 0;
}