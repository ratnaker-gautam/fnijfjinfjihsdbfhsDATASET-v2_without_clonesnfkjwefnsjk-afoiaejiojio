//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: careful
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define BRICK_WIDTH 6
#define BRICK_HEIGHT 2
#define PADDLE_WIDTH 12
#define PADDLE_HEIGHT 1
#define BALL_RADIUS 1
#define BRICKS_IN_ROW 10
#define BRICK_ROWS 5
#define GAME_WIDTH BRICKS_IN_ROW * BRICK_WIDTH
#define GAME_HEIGHT BRICK_ROWS * BRICK_HEIGHT + 3

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y, isAlive;
} Brick;

Brick bricks[BRICK_ROWS][BRICKS_IN_ROW];
Paddle paddle;
Ball ball;

void initializeGame() {
    // Initialize bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICKS_IN_ROW; j++) {
            bricks[i][j].x = j * BRICK_WIDTH + 1;
            bricks[i][j].y = i * BRICK_HEIGHT + 1;
            bricks[i][j].isAlive = 1;
        }
    }

    // Initialize paddle
    paddle.x = GAME_WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = GAME_HEIGHT - 1;

    // Initialize ball
    ball.x = GAME_WIDTH / 2;
    ball.y = GAME_HEIGHT - 2;
}

void drawBricks() {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICKS_IN_ROW; j++) {
            if (bricks[i][j].isAlive) {
                mvprintw(bricks[i][j].y, bricks[i][j].x, "####");
            }
        }
    }
}

void drawPaddle() {
    mvprintw(paddle.y, paddle.x, "==========");
}

void drawBall() {
    mvprintw(ball.y, ball.x, "O");
}

void updateBall(int *dx, int *dy) {
    // Move the ball
    ball.x += *dx;
    ball.y += *dy;

    // Bounce off left and right walls
    if (ball.x <= 1 || ball.x >= GAME_WIDTH - 1) {
        *dx = -(*dx);
    }

    // Bounce off top
    if (ball.y <= 0) {
        *dy = -(*dy);
    }

    // Check for collision with paddle
    if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x <= paddle.x + PADDLE_WIDTH) {
        *dy = -(*dy);
    }

    // Check for collision with bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICKS_IN_ROW; j++) {
            if (bricks[i][j].isAlive && ball.x >= bricks[i][j].x && ball.x <= bricks[i][j].x + 4 &&
                ball.y >= bricks[i][j].y && ball.y <= bricks[i][j].y + 1) {
                bricks[i][j].isAlive = 0;
                *dy = -(*dy);
                return;
            }
        }
    }

    // Game Over if ball falls below paddle
    if (ball.y >= GAME_HEIGHT) {
        mvprintw(GAME_HEIGHT / 2, GAME_WIDTH / 2 - 5, "GAME OVER!");
        refresh();
        sleep(2);
        endwin();
        exit(0);
    }
}

int main() {
    int dx = 1, dy = -1;
    char input;

    initscr();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(100); // Set timeout for input

    initializeGame();

    while (1) {
        clear();
        drawBricks();
        drawPaddle();
        drawBall();
        refresh();

        updateBall(&dx, &dy);

        // Get user input
        input = getch();
        if (input == KEY_LEFT && paddle.x > 1) {
            paddle.x -= 2;
        } else if (input == KEY_RIGHT && paddle.x < GAME_WIDTH - PADDLE_WIDTH - 2) {
            paddle.x += 2;
        }
    }

    endwin();
    return 0;
}