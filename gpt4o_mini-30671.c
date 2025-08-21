//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: rigorous
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define PADDLE_WIDTH 10
#define BRICK_ROWS 5
#define BRICK_COLS 10
#define BRICK_WIDTH 8
#define BRICK_HEIGHT 2
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 24

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
    int width;
} Paddle;

typedef struct {
    int x, y;
    int hit;
} Brick;

void initializeBricks(Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].x = j * (BRICK_WIDTH + 1) + 1;
            bricks[i][j].y = i * (BRICK_HEIGHT + 1) + 2;
            bricks[i][j].hit = 0; // Not hit initially
        }
    }
}

void drawPaddle(Paddle paddle) {
    mvprintw(paddle.y, paddle.x, "===========");
}

void drawBall(Ball ball) {
    mvprintw(ball.y, ball.x, "O");
}

void drawBricks(Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (!bricks[i][j].hit) {
                mvprintw(bricks[i][j].y, bricks[i][j].x, "########");
            }
        }
    }
}

int checkCollision(Ball *ball, Paddle paddle) {
    return (ball->x >= paddle.x && ball->x <= paddle.x + paddle.width 
            && ball->y == paddle.y - 1);
}

int checkBrickCollision(Ball *ball, Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (!bricks[i][j].hit &&
                ball->x >= bricks[i][j].x && ball->x < bricks[i][j].x + BRICK_WIDTH &&
                ball->y >= bricks[i][j].y && ball->y < bricks[i][j].y + BRICK_HEIGHT) {
                bricks[i][j].hit = 1; // Mark as hit
                return 1; // Collision detected
            }
        }
    }
    return 0; // No collision
}

void gameLoop() {
    Paddle paddle = {SCREEN_WIDTH / 2 - PADDLE_WIDTH / 2, SCREEN_HEIGHT - 1, PADDLE_WIDTH};
    Ball ball = {SCREEN_WIDTH / 2, SCREEN_HEIGHT - 2};
    int directionX = 1, directionY = -1;

    Brick bricks[BRICK_ROWS][BRICK_COLS];
    initializeBricks(bricks);

    while (1) {
        clear();
        drawBricks(bricks);
        drawPaddle(paddle);
        drawBall(ball);
        refresh();

        ball.x += directionX;
        ball.y += directionY;

        // Collision with walls
        if (ball.x <= 0 || ball.x >= SCREEN_WIDTH - 1) {
            directionX *= -1;
        }

        if (ball.y <= 0) {
            directionY *= -1;
        }

        if (ball.y >= SCREEN_HEIGHT) {
            mvprintw(SCREEN_HEIGHT / 2, SCREEN_WIDTH / 2 - 5, "Game Over!");
            refresh();
            break; // End game if ball falls below screen
        }

        // Collision with paddle
        if (checkCollision(&ball, paddle)) {
            directionY *= -1;
        }

        // Collision with bricks
        if (checkBrickCollision(&ball, bricks)) {
            directionY *= -1;
        }

        // Paddle movement
        int ch = getch();
        if (ch == KEY_LEFT && paddle.x > 0) {
            paddle.x--;
        }
        if (ch == KEY_RIGHT && paddle.x < SCREEN_WIDTH - PADDLE_WIDTH) {
            paddle.x++;
        }

        usleep(50000); // Control speed
    }
}

int main() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(FALSE);

    srand(time(NULL));
    gameLoop();

    endwin();
    return 0;
}