//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: futuristic
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define NUM_BRICKS 10

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
    int width;
} Paddle;

typedef struct {
    int x, y;
    int isActive;
} Brick;

void initBricks(Brick bricks[], int numBricks) {
    for (int i = 0; i < numBricks; i++) {
        bricks[i].x = (WIDTH / numBricks) * i + 2;
        bricks[i].y = 2;
        bricks[i].isActive = 1;
    }
}

void drawPaddle(Paddle paddle) {
    for (int i = 0; i < paddle.width; i++) {
        mvaddch(HEIGHT - 1, paddle.x + i, '=');
    }
}

void drawBall(Ball ball) {
    mvaddch(ball.y, ball.x, 'O');
}

void drawBricks(Brick bricks[], int numBricks) {
    for (int i = 0; i < numBricks; i++) {
        if (bricks[i].isActive) {
            mvaddch(bricks[i].y, bricks[i].x, '#');
        }
    }
}

int main() {
    initscr();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(100);
    srand(time(NULL));

    Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 1, PADDLE_WIDTH};
    Ball ball = {WIDTH / 2, HEIGHT / 2,};
    int ball_dx = 1, ball_dy = -1;

    Brick bricks[NUM_BRICKS];
    initBricks(bricks, NUM_BRICKS);

    while (1) {
        clear();
        drawBricks(bricks, NUM_BRICKS);
        drawBall(ball);
        drawPaddle(paddle);

        // Move the ball
        ball.x += ball_dx;
        ball.y += ball_dy;

        // Ball collision with walls
        if (ball.x <= 0 || ball.x >= WIDTH - 1) {
            ball_dx = -ball_dx;
        }
        if (ball.y <= 0) {
            ball_dy = -ball_dy;
        }
        if (ball.y >= HEIGHT) {
            break; // Game Over
        }

        // Ball collision with paddle
        if (ball.y == HEIGHT - 2 && ball.x >= paddle.x && ball.x < paddle.x + paddle.width) {
            ball_dy = -ball_dy;
        }

        // Ball collision with bricks
        for (int i = 0; i < NUM_BRICKS; i++) {
            if (bricks[i].isActive && ball.y == bricks[i].y + 1 && ball.x >= bricks[i].x && ball.x < bricks[i].x + 1) {
                bricks[i].isActive = 0;
                ball_dy = -ball_dy;
                break;
            }
        }

        // User input for paddle movement
        int ch = getch();
        if (ch == KEY_RIGHT && paddle.x < WIDTH - paddle.width) {
            paddle.x++;
        } else if (ch == KEY_LEFT && paddle.x > 0) {
            paddle.x--;
        }

        refresh();
    }

    endwin();
    return 0;
}