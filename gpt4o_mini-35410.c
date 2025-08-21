//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: active
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_SIZE 1
#define WIN_WIDTH 80
#define WIN_HEIGHT 24
#define AI_SPEED 1

typedef struct {
    int x, y; // Position of the paddle
} Paddle;

typedef struct {
    int x, y; // Position of the ball
    int dirX, dirY; // Direction of the ball
} Ball;

void drawPaddle(Paddle paddle) {
    for(int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(paddle.y + i, paddle.x, "|");
    }
}

void drawBall(Ball ball) {
    mvprintw(ball.y, ball.x, "O");
}

void moveBall(Ball *ball, Paddle player, Paddle ai) {
    ball->x += ball->dirX;
    ball->y += ball->dirY;

    // Ball collision with top and bottom
    if(ball->y <= 0 || ball->y >= WIN_HEIGHT - 1) {
        ball->dirY *= -1;
    }

    // Ball collision with paddles
    if(ball->x == player.x + PADDLE_WIDTH && ball->y >= player.y && ball->y < player.y + PADDLE_HEIGHT) {
        ball->dirX *= -1;
    }

    if(ball->x == ai.x && ball->y >= ai.y && ball->y < ai.y + PADDLE_HEIGHT) {
        ball->dirX *= -1;
    }

    // Reset ball if it goes out of bounds
    if(ball->x < 0 || ball->x >= WIN_WIDTH) {
        ball->x = WIN_WIDTH / 2;
        ball->y = WIN_HEIGHT / 2;
        ball->dirX = (rand() % 2 == 0) ? 1 : -1;
        ball->dirY = (rand() % 2 == 0) ? 1 : -1;
    }
}

void moveAI(Paddle *ai, Ball ball) {
    if (ball.dirX < 0) { // Only chase when the ball is coming towards AI
        if (ball.y < ai->y) {
            ai->y -= AI_SPEED;
        } else if (ball.y >= ai->y + PADDLE_HEIGHT) {
            ai->y += AI_SPEED;
        }
    }

    // Keep AI paddle in bounds
    if (ai->y < 0) ai->y = 0;
    if (ai->y > WIN_HEIGHT - PADDLE_HEIGHT) ai->y = WIN_HEIGHT - PADDLE_HEIGHT;
}

int main() {
    srand(time(NULL));
    initscr();
    noecho();
    cbreak();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    timeout(100); // Set a timeout for getch

    Paddle player = {1, (WIN_HEIGHT - PADDLE_HEIGHT) / 2};
    Paddle ai = {WIN_WIDTH - 2, (WIN_HEIGHT - PADDLE_HEIGHT) / 2};
    Ball ball = {WIN_WIDTH / 2, WIN_HEIGHT / 2, 1, 1};

    while (1) {
        clear();
        drawPaddle(player);
        drawPaddle(ai);
        drawBall(ball);
        refresh();

        int ch = getch();
        if (ch == 'q') break; // Quit the game
        if (ch == 'w' && player.y > 0) player.y--; // Move paddle up
        if (ch == 's' && player.y < WIN_HEIGHT - PADDLE_HEIGHT) player.y++; // Move paddle down

        moveBall(&ball, player, ai);
        moveAI(&ai, ball);
    }

    endwin();
    return 0;
}