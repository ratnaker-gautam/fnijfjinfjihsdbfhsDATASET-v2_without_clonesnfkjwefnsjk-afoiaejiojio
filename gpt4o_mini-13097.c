//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BALL 'O'
#define BRICK '#'
#define EMPTY ' '

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
} Brick;

void initialize();
void draw(Ball ball, Paddle paddle, Brick bricks[], int brickCount, int score);
void update(Ball *ball, Paddle *paddle, Brick bricks[], int *brickCount, int *score);
bool collisionDetection(Ball *ball, Paddle *paddle);
bool brickCollision(Ball *ball, Brick bricks[], int *brickCount);
void endGame(int score);

int main() {
    Ball ball = {WIDTH / 2, HEIGHT - 3};
    Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 2};
    Brick bricks[30];
    int brickCount = 0;
    int score = 0;

    // Initialize bricks
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 6; j++) {
            bricks[brickCount++] = (Brick){j * 6 + 2, i + 2};
        }
    }

    initialize();
    while (true) {
        draw(ball, paddle, bricks, brickCount, score);
        update(&ball, &paddle, bricks, &brickCount, &score);
        if (ball.y >= HEIGHT) {
            endGame(score);
            break;
        }
        usleep(100000); // Control game speed
    }
    endwin();
    return 0;
}

void initialize() {
    initscr();
    curs_set(FALSE);
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    timeout(0);
}

void draw(Ball ball, Paddle paddle, Brick bricks[], int brickCount, int score) {
    clear();
    mvprintw(0, 0, "Score: %d", score);
    
    // Draw bricks
    for (int i = 0; i < brickCount; i++) {
        mvaddch(bricks[i].y, bricks[i].x, BRICK);
    }

    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(paddle.y, paddle.x + i, '=');
    }

    // Draw ball
    mvaddch(ball.y, ball.x, BALL);
    refresh();
}

void update(Ball *ball, Paddle *paddle, Brick bricks[], int *brickCount, int *score) {
    int ch = getch();
    // Move paddle
    if (ch == KEY_LEFT && paddle->x > 0) {
        paddle->x--;
    } else if (ch == KEY_RIGHT && (paddle->x + PADDLE_WIDTH) < WIDTH) {
        paddle->x++;
    }

    // Update ball position
    ball->y--;

    // Ball bouncing logic
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->x = ball->x <= 0 ? 1 : WIDTH - 2;
    }
    if (collisionDetection(ball, paddle) || ball->y <= 0) {
        ball->y = ball->y <= 0 ? 1 : ball->y + 1; // Reverses direction
    }
    
    // Check for brick collision
    if (brickCollision(ball, bricks, brickCount)) {
        (*score) += 10; // Increase score for destroying a brick
    }
}

bool collisionDetection(Ball *ball, Paddle *paddle) {
    if (ball->y == paddle->y && ball->x >= paddle->x && ball->x < paddle->x + PADDLE_WIDTH) {
        ball->y--;
        return true;
    }
    return false;
}

bool brickCollision(Ball *ball, Brick bricks[], int *brickCount) {
    for (int i = 0; i < *brickCount; i++) {
        if (ball->y == bricks[i].y && ball->x == bricks[i].x) {
            bricks[i] = bricks[--(*brickCount)]; // Remove brick
            return true;
        }
    }
    return false;
}

void endGame(int score) {
    clear();
    mvprintw(HEIGHT / 2, WIDTH / 2 - 5, "Game Over!");
    mvprintw(HEIGHT / 2 + 1, WIDTH / 2 - 5, "Score: %d", score);
    refresh();
    getch();
}