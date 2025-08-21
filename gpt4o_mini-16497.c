//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_ROWS 5
#define BRICK_COLS 8
#define PADDLE_WIDTH 7

// Structure definitions
typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y, dx, dy;
} Ball;

typedef struct {
    int x, y;
    int hit;
} Brick;

// Function declarations
void clear_screen();
void setup_bricks(Brick bricks[BRICK_ROWS][BRICK_COLS]);
void draw_paddle(Paddle paddle);
void draw_ball(Ball ball);
void draw_bricks(Brick bricks[BRICK_ROWS][BRICK_COLS]);
void check_collision(Ball *ball, Paddle paddle, Brick bricks[BRICK_ROWS][BRICK_COLS]);
void handle_input(Paddle *paddle);
int get_key();

int main() {
    Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 2};
    Ball ball = {WIDTH / 2, HEIGHT - 3, 1, -1};
    Brick bricks[BRICK_ROWS][BRICK_COLS];
    setup_bricks(bricks);

    clear_screen();

    while (1) {
        // Draw everything
        draw_bricks(bricks);
        draw_paddle(paddle);
        draw_ball(ball);

        // Handle input
        handle_input(&paddle);

        // Update ball position
        ball.x += ball.dx;
        ball.y += ball.dy;

        // Check for wall collision
        if (ball.x <= 0 || ball.x >= WIDTH - 1) ball.dx *= -1;
        if (ball.y <= 0) ball.dy *= -1;  // Hit the top wall
        if (ball.y >= HEIGHT) {
            fprintf(stderr, "The ball has escaped! Game Over.\n");
            break;  // Ball fell out of bounds
        }

        // Check collision with paddle and bricks
        check_collision(&ball, paddle, bricks);

        usleep(100000); // Slow down the loop
    }

    return 0;
}

void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape code to clear screen
}

void setup_bricks(Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int i = 0; i < BRICK_ROWS; i++)
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].x = j * (WIDTH / BRICK_COLS);
            bricks[i][j].y = i + 1;
            bricks[i][j].hit = 0; // Brick is not hit yet
        }
}

void draw_paddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        if (i + paddle.x < WIDTH) {
            printf("\033[%d;%dH=", paddle.y, paddle.x + i);
        }
    }
}

void draw_ball(Ball ball) {
    printf("\033[%d;%dO", ball.y, ball.x);
}

void draw_bricks(Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (!bricks[i][j].hit) {
                printf("\033[%d;%dX", bricks[i][j].y, bricks[i][j].x);
            }
        }
    }
}

void check_collision(Ball *ball, Paddle paddle, Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    // Check collision with paddle
    if (ball->y == paddle.y && ball->x >= paddle.x && ball->x < paddle.x + PADDLE_WIDTH) {
        ball->dy *= -1;
        ball->y = paddle.y - 1; // Keep ball above paddle
    }

    // Check collision with bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (!bricks[i][j].hit && ball->x >= bricks[i][j].x && ball->x < bricks[i][j].x + (WIDTH / BRICK_COLS) && 
                ball->y == bricks[i][j].y) {
                bricks[i][j].hit = 1;
                ball->dy *= -1;
                ball->y = bricks[i][j].y - 1; // Keep ball above the brick
            }
        }
    }
}

void handle_input(Paddle *paddle) {
    struct termios oldt, newt;
    char c;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    if (get_key() == 'a' && paddle->x > 0) paddle->x--;
    if (get_key() == 'd' && paddle->x < WIDTH - PADDLE_WIDTH) paddle->x++;

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}

int get_key() {
    int c = getchar();
    return c;
}