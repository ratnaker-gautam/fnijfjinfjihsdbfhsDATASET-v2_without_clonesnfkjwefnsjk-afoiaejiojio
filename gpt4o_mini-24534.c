//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: retro
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 60
#define HEIGHT 20
#define PADDLE_WIDTH 12
#define BRICK_WIDTH 5
#define BRICK_HEIGHT 2
#define NUM_BRICKS 30

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int isActive;
} Brick;

void initializeBricks(Brick *bricks) {
    for (int i = 0; i < NUM_BRICKS; i++) {
        bricks[i].x = (i % (WIDTH / BRICK_WIDTH)) * BRICK_WIDTH + 1;
        bricks[i].y = (i / (WIDTH / BRICK_WIDTH)) * BRICK_HEIGHT + 1;
        bricks[i].isActive = 1;
    }
}

void drawBricks(Brick *bricks) {
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i].isActive) {
            mvprintw(bricks[i].y, bricks[i].x, "#####");
        }
    }
}

void drawPaddle(Paddle paddle) {
    mvprintw(paddle.y, paddle.x, "========");
}

void drawBall(Ball ball) {
    mvaddch(ball.y, ball.x, 'O');
}

void updateBallPosition(Ball *ball, int *ballDirectionX, int *ballDirectionY) {
    ball->x += *ballDirectionX;
    ball->y += *ballDirectionY;

    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        *ballDirectionX = -(*ballDirectionX);
    }
    
    if (ball->y <= 0) {
        *ballDirectionY = -(*ballDirectionY);
    }
}

int checkCollision(Ball *ball, Paddle paddle) {
    if (ball->y == paddle.y - 1 && ball->x >= paddle.x && ball->x < paddle.x + PADDLE_WIDTH) {
        return 1;
    }
    return 0;
}

int checkBrickCollision(Ball *ball, Brick *bricks) {
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i].isActive && ball->y == bricks[i].y + 1 &&
            ball->x >= bricks[i].x && ball->x < bricks[i].x + BRICK_WIDTH) {
            bricks[i].isActive = 0;
            return 1;
        }
    }
    return 0;
}

int main() {
    initscr();          // Start ncurses mode
    noecho();          // Don't echo pressed keys
    curs_set(FALSE);   // Hide the cursor
    keypad(stdscr, TRUE); // Enable special keys
    timeout(100);      // Set input timeout

    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 1};
    Brick bricks[NUM_BRICKS];

    int ballDirectionX = 1, ballDirectionY = -1;

    initializeBricks(bricks);

    while (1) {
        clear();
        drawBricks(bricks);
        drawPaddle(paddle);
        drawBall(ball);

        updateBallPosition(&ball, &ballDirectionX, &ballDirectionY);

        if (checkCollision(&ball, paddle)) {
            ballDirectionY = -ballDirectionY;
        }

        if (checkBrickCollision(&ball, bricks)) {
            ballDirectionY = -ballDirectionY;
        }

        if (ball.y >= HEIGHT) {
            mvprintw(HEIGHT / 2, WIDTH / 2 - 4, "Game Over!");
            break;
        }

        refresh();
        usleep(30000); // Sleep for a while to control the speed

        int ch = getch();
        if (ch == 'q') break; // Quit if 'q' is pressed
        if (ch == KEY_LEFT && paddle.x > 0) paddle.x--;
        if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) paddle.x++;
    }

    endwin(); // End ncurses mode
    return 0;
}