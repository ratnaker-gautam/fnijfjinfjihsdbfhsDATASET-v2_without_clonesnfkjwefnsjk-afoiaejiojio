//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: configurable
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40   // width of the game area
#define HEIGHT 20  // height of the game area
#define BALL_CHAR 'O'
#define PADDLE_CHAR '='
#define BRICK_CHAR '#'

typedef struct {
    int x, y;
    int dir_x, dir_y;
} Ball;

typedef struct {
    int x, y, width;
} Paddle;

typedef struct {
    int x, y;
    int active; // 1 if active, 0 if destroyed
} Brick;

void initBricks(Brick bricks[], int brickCount) {
    for (int i = 0; i < brickCount; i++) {
        bricks[i].x = i % (WIDTH / 4) * 4 + 2; // space bricks out
        bricks[i].y = i / (WIDTH / 4) + 1; // single row for bricks
        bricks[i].active = 1; // active by default
    }
}

void drawBall(Ball *ball) {
    mvaddch(ball->y, ball->x, BALL_CHAR);
}

void drawPaddle(Paddle *paddle) {
    for (int i = 0; i < paddle->width; i++) {
        mvaddch(paddle->y, paddle->x + i, PADDLE_CHAR);
    }
}

void drawBricks(Brick bricks[], int brickCount) {
    for (int i = 0; i < brickCount; i++) {
        if (bricks[i].active) {
            mvaddch(bricks[i].y, bricks[i].x, BRICK_CHAR);
        }
    }
}

void updateBall(Ball *ball, Paddle *paddle, Brick bricks[], int brickCount) {
    ball->x += ball->dir_x;
    ball->y += ball->dir_y;

    // Wall collision
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->dir_x *= -1; // reflect
    }
    if (ball->y <= 0) {
        ball->dir_y *= -1; // reflect
    }

    // Paddle collision
    if (ball->y == paddle->y - 1 && ball->x >= paddle->x && ball->x < paddle->x + paddle->width) {
        ball->dir_y *= -1; // reflect
    }

    // Brick collision
    for (int i = 0; i < brickCount; i++) {
        if (bricks[i].active && ball->y == bricks[i].y && ball->x >= bricks[i].x && ball->x < bricks[i].x + 4) {
            bricks[i].active = 0; // destroy brick
            ball->dir_y *= -1; // reflect
        }
    }

    // Floor collision
    if (ball->y >= HEIGHT) {
        // game over
        mvprintw(HEIGHT / 2, WIDTH / 2 - 5, "GAME OVER!");
        refresh();
        getch();
        exit(0);
    }
}

int main() {
    srand(time(0));
    initscr(); // initialize ncurses
    noecho();  // don't echo user input
    cbreak();  // use cbreak mode
    curs_set(FALSE); // hide the cursor

    // Initialize game objects
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, -1}; // starting position and direction
    Paddle paddle = {WIDTH / 2 - 2, HEIGHT - 1, 5}; // starting position and size
    Brick bricks[WIDTH / 4 * 5]; // assuming a certain number of bricks
    initBricks(bricks, sizeof(bricks) / sizeof(Brick));

    while (1) {
        clear(); // clear the screen
        drawBall(&ball);
        drawPaddle(&paddle);
        drawBricks(bricks, sizeof(bricks) / sizeof(Brick));
        refresh(); // refresh the screen

        // Control paddle
        int ch = getch();
        if (ch == 'a' && paddle.x > 0) {
            paddle.x--;
        } else if (ch == 'd' && paddle.x + paddle.width < WIDTH - 1) {
            paddle.x++;
        }
        
        updateBall(&ball, &paddle, bricks, sizeof(bricks) / sizeof(Brick));

        // Delay to control the ball speed
        napms(50);
    }

    endwin(); // end ncurses mode
    return 0;
}