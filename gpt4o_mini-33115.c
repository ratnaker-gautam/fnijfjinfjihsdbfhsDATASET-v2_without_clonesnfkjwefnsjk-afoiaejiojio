//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: expert-level
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 7

typedef struct {
    int x, y;
    int dirX, dirY;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int active;
} Brick;

Ball ball;
Paddle paddle;
Brick bricks[BRICK_ROWS][BRICK_COLS];

void initGame() {
    srand(time(NULL));

    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dirX = 1;
    ball.dirY = 1;

    paddle.x = (WIDTH - PADDLE_WIDTH) / 2;
    paddle.y = HEIGHT - 1;

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].active = 1;
        }
    }
}

void draw() {
    clear();
    mvaddch(ball.y, ball.x, 'O');

    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(paddle.y, paddle.x + i, '=');
    }

    // Draw bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].active) {
                mvaddch(i + 1, j * 5 + 1, '#');
            }
        }
    }

    refresh();
}

void update() {
    ball.x += ball.dirX;
    ball.y += ball.dirY;

    // Ball collision with walls
    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        ball.dirX = -ball.dirX;
    }
    if (ball.y <= 0) {
        ball.dirY = -ball.dirY;
    }
    if (ball.y >= HEIGHT) {
        // Game over: Ball fell below the paddle
        endwin();
        exit(0);
    }

    // Ball collision with paddle
    if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
        ball.dirY = -ball.dirY;
        // Slightly adjust the ball's direction based on where it hits the paddle
        int hitPos = ball.x - paddle.x;
        if (hitPos < 2) ball.dirX = -1;          // Hit left side.
        else if (hitPos >= 5) ball.dirX = 1;     // Hit right side.
        else ball.dirX = 0;                      // Hit center (no horizontal change).
    }

    // Ball collision with bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].active) {
                int brickX = j * 5 + 1;
                int brickY = i + 1;
                if (ball.x >= brickX && ball.x < brickX + 3 && ball.y == brickY) {
                    ball.dirY = -ball.dirY;
                    bricks[i][j].active = 0;  // Destroy brick
                }
            }
        }
    }
}

void handleInput() {
    int ch = getch();
    if (ch == KEY_LEFT && paddle.x > 0) {
        paddle.x--;
    } else if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) {
        paddle.x++;
    }
}

int main() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    timeout(100);

    initGame();

    while (1) {
        draw();
        handleInput();
        update();
        usleep(100000);  // Sleep to control game speed
    }

    endwin();
    return 0;
}