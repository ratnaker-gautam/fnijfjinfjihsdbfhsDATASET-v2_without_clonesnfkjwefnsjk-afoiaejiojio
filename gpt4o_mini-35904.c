//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <curses.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_BRICKS 100
#define PADDLE_WIDTH 7
#define BALL_CHAR 'O'
#define PADDLE_CHAR '='
#define BRICK_CHAR '#'
#define EMPTY_CHAR ' '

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

Ball ball;
Paddle paddle;
Brick bricks[MAX_BRICKS];
int brickCount = 0;
int score = 0;
int gameRunning = 1;

void setup() {
    // Initialize ball
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 2;

    // Initialize paddle
    paddle.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = HEIGHT - 1;

    // Initialize bricks
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 8; j++) {
            bricks[brickCount].x = j * 5 + 2;  // space between bricks
            bricks[brickCount].y = i + 1;       // bricks start after the paddle
            bricks[brickCount].isActive = 1;    // active bricks
            brickCount++;
        }
    }
}

void draw() {
    clear();
    for (int i = 0; i < brickCount; i++) {
        if (bricks[i].isActive) {
            mvaddch(bricks[i].y, bricks[i].x, BRICK_CHAR);
        }
    }

    mvaddch(ball.y, ball.x, BALL_CHAR);
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(paddle.y, paddle.x + i, PADDLE_CHAR);
    }

    mvprintw(0, 0, "Score: %d", score);
    refresh();
}

void update() {
    // Ball movement logic
    ball.x += 1; 
    ball.y -= 1; 

    // Collision with walls
    if (ball.x <= 0 || ball.x >= WIDTH - 1)
        ball.x = WIDTH - ball.x - 1;  // bounce back

    if (ball.y <= 0)
        ball.y = 1;  // bounce back

    // Collision with paddle
    if (ball.y == paddle.y && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
        ball.y = paddle.y - 1;  // set the ball above the paddle
    }

    // Collision with bricks
    for (int i = 0; i < brickCount; i++) {
        if (bricks[i].isActive && ball.y == bricks[i].y && ball.x >= bricks[i].x && ball.x < bricks[i].x + 3) {
            bricks[i].isActive = 0;  // deactivate brick
            ball.y = bricks[i].y + 1;  // bounce back
            score += 10;  // increase score
        }
    }

    // Ball goes out of bounds
    if (ball.y >= HEIGHT) {
        gameRunning = 0;  // end game condition
    }
}

void controls() {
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

    setup();
    
    while (gameRunning) {
        draw();
        controls();
        update();
        usleep(10000); // sleep for a bit to control speed
    }

    endwin();
    printf("Game Over! Your score: %d\n", score);
    return 0;
}