//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define INITIAL_BALL_Y_SPEED -1
#define INITIAL_BALL_X_SPEED 1

typedef struct {
    int x;
    int y;
} Ball;

typedef struct {
    int x;
    int y;
} Paddle;

typedef struct {
    char shape;
    int destroyed;
} Brick;

void initBricks(Brick bricks[5][10]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 10; j++) {
            bricks[i][j].shape = '#';
            bricks[i][j].destroyed = 0;
        }
    }
}

void drawPaddle(Paddle paddle) {
    mvprintw(paddle.y, paddle.x, "-------");
}

void drawBall(Ball ball) {
    mvprintw(ball.y, ball.x, "O");
}

void drawBricks(Brick bricks[5][10]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 10; j++) {
            if (!bricks[i][j].destroyed) {
                mvprintw(i + 1, j * 4 + 1, "%c", bricks[i][j].shape);
            }
        }
    }
}

int checkCollision(Ball *ball, Paddle paddle) {
    if (ball->y == paddle.y && ball->x >= paddle.x && ball->x <= paddle.x + PADDLE_WIDTH) {
        return 1;
    }
    return 0;
}

int checkBrickCollision(Ball *ball, Brick bricks[5][10]) {
    int brickX = ball->x / 4;
    int brickY = ball->y - 1;
    
    if (brickY >= 0 && brickY < 5 && brickX >= 0 && brickX < 10 && !bricks[brickY][brickX].destroyed) {
        bricks[brickY][brickX].destroyed = 1;
        return 1;
    }
    return 0;
}

void startGame() {
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    timeout(100);

    Paddle paddle = { WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 1 };
    Ball ball = { WIDTH / 2, HEIGHT - 2 };
    int ballSpeedX = INITIAL_BALL_X_SPEED;
    int ballSpeedY = INITIAL_BALL_Y_SPEED;
    Brick bricks[5][10];
    int score = 0;

    initBricks(bricks);

    while (1) {
        clear();
        drawBricks(bricks);
        drawPaddle(paddle);
        drawBall(ball);
        
        mvprintw(HEIGHT + 1, 0, "Score: %d", score);
        refresh();

        int ch = getch();
        if (ch == KEY_LEFT && paddle.x > 0) {
            paddle.x--;
        }
        else if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) {
            paddle.x++;
        }

        ball.x += ballSpeedX;
        ball.y += ballSpeedY;

        if (ball.x <= 0 || ball.x >= WIDTH - 1) {
            ballSpeedX = -ballSpeedX;
        }
        if (ball.y <= 0) {
            ballSpeedY = -ballSpeedY;
        }
        if (ball.y >= HEIGHT) {
            break; // End game if the ball goes below the screen.
        }

        if (checkCollision(&ball, paddle)) {
            ballSpeedY = -ballSpeedY;
        }

        if (checkBrickCollision(&ball, bricks)) {
            ballSpeedY = -ballSpeedY;
            score += 10; // Increase score on brick hit.
        }

        usleep(20000); // Control game speed
    }

    endwin();
    printf("Game Over! Final Score: %d\n", score);
}

int main() {
    startGame();
    return 0;
}