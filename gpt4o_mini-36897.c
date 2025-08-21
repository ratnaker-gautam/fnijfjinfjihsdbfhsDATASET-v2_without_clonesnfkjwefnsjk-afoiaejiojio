//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 6
#define BALL_CHAR 'O'
#define PADDLE_CHAR '='
#define BRICK_CHAR '#'

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int isAlive;
} Brick;

void initBricks(Brick bricks[], int rows, int cols);
void drawBricks(Brick bricks[], int rows, int cols);
void drawBall(Ball ball);
void drawPaddle(Paddle paddle);
void updatePosition(Ball* ball, Paddle paddle, Brick bricks[], int rows, int cols, int* score);
int checkCollision(Ball ball, Paddle paddle);
void gameOver(int score);

int main() {
    int ch;
    Ball ball = {WIDTH / 2, HEIGHT - 3};
    Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 1};
    int score = 0;
    Brick bricks[3][8];
    initscr();
    noecho();
    cbreak();
    timeout(100);
    keypad(stdscr, TRUE);
    
    initBricks((Brick*)bricks, 3, 8);

    while (1) {
        clear();
        drawBricks((Brick*)bricks, 3, 8);
        drawBall(ball);
        drawPaddle(paddle);
        mvprintw(HEIGHT + 1, 0, "Score: %d", score);
        
        ch = getch();
        if (ch == KEY_LEFT && paddle.x > 0) {
            paddle.x--;
        } else if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) {
            paddle.x++;
        } else if (ch == 'q') {
            break;
        }
        
        updatePosition(&ball, paddle, (Brick*)bricks, 3, 8, &score);
        usleep(50000);
    }
    
    endwin();
    printf("Game Over! Your score is: %d\n", score);
    return 0;
}

void initBricks(Brick bricks[], int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            bricks[i * cols + j].x = j * (WIDTH / cols);
            bricks[i * cols + j].y = i + 1;
            bricks[i * cols + j].isAlive = 1;
        }
    }
}

void drawBricks(Brick bricks[], int rows, int cols) {
    for (int i = 0; i < rows * cols; ++i) {
        if (bricks[i].isAlive) {
            mvaddch(bricks[i].y, bricks[i].x, BRICK_CHAR);
        }
    }
}

void drawBall(Ball ball) {
    mvaddch(ball.y, ball.x, BALL_CHAR);
}

void drawPaddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_WIDTH; ++i) {
        mvaddch(paddle.y, paddle.x + i, PADDLE_CHAR);
    }
}

void updatePosition(Ball* ball, Paddle paddle, Brick bricks[], int rows, int cols, int* score) {
    static int dirX = 1, dirY = -1;
    if (ball->x <= 0 || ball->x >= WIDTH - 1) dirX = -dirX;
    if (ball->y <= 0) dirY = -dirY;
    
    if (checkCollision(*ball, paddle)) {
        dirY = -dirY;
    }
    
    for (int i = 0; i < rows * cols; i++) {
        if (bricks[i].isAlive && ball->y == bricks[i].y && ball->x == bricks[i].x) {
            bricks[i].isAlive = 0;
            dirY = -dirY;
            (*score)++;
            break;
        }
    }
    
    ball->x += dirX;
    ball->y += dirY;

    if (ball->y >= HEIGHT) {
        gameOver(*score);
        exit(0);
    }
}

int checkCollision(Ball ball, Paddle paddle) {
    return (ball.y == paddle.y && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH);
}

void gameOver(int score) {
    clear();
    mvprintw(HEIGHT / 2, WIDTH / 2 - 8, "Game Over!");
    mvprintw(HEIGHT / 2 + 1, WIDTH / 2 - 8, "Score: %d", score);
    refresh();
    sleep(2); // Sleep for 2 seconds to show the game over screen
}