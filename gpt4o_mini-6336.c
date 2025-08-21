//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '='
#define BRICK_SYMBOL '#'
#define EMPTY_SYMBOL ' '

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

char grid[HEIGHT][WIDTH];

void clear_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = EMPTY_SYMBOL;
        }
    }
}

void draw_grid() {
    printf("\033[H\033[J"); // Clear screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

void place_paddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        if (paddle.x + i < WIDTH) {
            grid[paddle.y][paddle.x + i] = PADDLE_SYMBOL;
        }
    }
}

void place_ball(Ball ball) {
    if (ball.x < WIDTH && ball.y < HEIGHT) {
        grid[ball.y][ball.x] = BALL_SYMBOL;
    }
}

void place_brick(int row, int col) {
    if (row < HEIGHT && col < WIDTH) {
        grid[row][col] = BRICK_SYMBOL;
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update_ball(Ball *ball, int *dx, int *dy, Paddle paddle) {
    if (ball->x <= 0 || ball->x >= WIDTH - 1) *dx *= -1;
    if (ball->y <= 0) *dy *= -1;
    if (ball->y >= paddle.y - 1 && ball->x >= paddle.x && ball->x < paddle.x + PADDLE_WIDTH) {
        *dy *= -1;
    }
    ball->x += *dx;
    ball->y += *dy;
}

void init_bricks() {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j % 3 == 0 && i < 3) {
                place_brick(i, j);
            }
        }
    }
}

int main() {
    Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 1};
    Ball ball = {WIDTH / 2, HEIGHT - 2};
    int dx = 1, dy = -1;
    int running = 1;

    clear_grid();
    init_bricks();
    
    while (running) {
        clear_grid();
        place_paddle(paddle);
        place_ball(ball);
        draw_grid();

        if (kbhit()) {
            char c = getchar();
            if (c == 'a' && paddle.x > 0) paddle.x--;
            if (c == 'd' && paddle.x < WIDTH - PADDLE_WIDTH) paddle.x++;
            if (c == 'q') running = 0; // Quit
        }

        update_ball(&ball, &dx, &dy, paddle);

        if (ball.y >= HEIGHT) {
            printf("Game Over! You lost.\n");
            running = 0;
        }

        usleep(100000); // 0.1 second delay
    }

    return 0;
}