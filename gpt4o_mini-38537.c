//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20
#define PADDLE_HEIGHT 1
#define PADDLE_WIDTH 10
#define BALL_SYMBOL 'O'
#define BRICK_SYMBOL '#'
#define PADDLE_SYMBOL '='

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int width, height;
    int isActive;
} Brick;

void drawPaddle(Paddle paddle) {
    mvprintw(paddle.y, paddle.x, PADDLE_SYMBOL);
    for (int i = 1; i < PADDLE_WIDTH; i++) {
        mvaddch(paddle.y, paddle.x + i, PADDLE_SYMBOL);
    }
}

void drawBall(Ball ball) {
    mvaddch(ball.y, ball.x, BALL_SYMBOL);
}

void drawBrick(Brick brick) {
    if (brick.isActive) {
        for (int i = 0; i < brick.width; i++) {
            mvaddch(brick.y, brick.x + i, BRICK_SYMBOL);
        }
    }
}

void initializeBricks(Brick bricks[], int brickCount) {
    for (int i = 0; i < brickCount; i++) {
        bricks[i].x = (i % 10) * 5 + 5; // spread bricks out
        bricks[i].y = i / 10 + 1; // two rows
        bricks[i].width = 4; // width of each brick
        bricks[i].height = 1; // height of each brick
        bricks[i].isActive = 1; // brick is active
    }
}

int checkCollision(Ball ball, Paddle paddle) {
    return (ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH && ball.y == paddle.y);
}

int checkBrickCollision(Ball *ball, Brick bricks[], int brickCount) {
    for (int i = 0; i < brickCount; i++) {
        if (bricks[i].isActive) {
            if (ball->x >= bricks[i].x && ball->x < bricks[i].x + bricks[i].width &&
                ball->y == bricks[i].y) {
                bricks[i].isActive = 0; // deactivate the brick
                ball->dy = -ball->dy; // bounce the ball
                return 1; // collision detected
            }
        }
    }
    return 0; // no collision
}

int main() {
    initscr(); // Initialize ncurses
    cbreak(); // Disable line buffering
    noecho(); // Don't echo the pressed keys
    keypad(stdscr, TRUE); // Enable special keys
    nodelay(stdscr, TRUE); // Make getch non-blocking
    curs_set(FALSE); // Hide the cursor

    Paddle paddle = {MAX_WIDTH / 2 - PADDLE_WIDTH / 2, MAX_HEIGHT - 1};
    Ball ball = {MAX_WIDTH / 2, MAX_HEIGHT / 2, 1, -1};
    
    const int brickCount = 20;
    Brick bricks[brickCount];
    initializeBricks(bricks, brickCount);

    while (1) {
        clear(); // Clear the screen

        // Draw everything
        drawPaddle(paddle);
        drawBall(ball);
        for (int i = 0; i < brickCount; i++) {
            drawBrick(bricks[i]);
        }

        refresh(); // Update the screen
        
        // Input Handling
        int ch = getch();
        if (ch == KEY_LEFT && paddle.x > 0) {
            paddle.x--;
        } else if (ch == KEY_RIGHT && (paddle.x + PADDLE_WIDTH < MAX_WIDTH)) {
            paddle.x++;
        } else if (ch == 'q') {
            break; // Break the loop to exit
        }

        // Move Ball
        ball.x += ball.dx;
        ball.y += ball.dy;

        // Check Border Collision
        if (ball.x <= 0 || ball.x >= MAX_WIDTH - 1) {
            ball.dx = -ball.dx; // bounce back
        }
        if (ball.y <= 0) {
            ball.dy = -ball.dy; // bounce back
        }

        // Check Paddle Collision
        if (checkCollision(ball, paddle)) {
            ball.dy = -ball.dy; // bounce back
        }

        // Check Brick Collision
        checkBrickCollision(&ball, bricks, brickCount);
        
        // Check for Game Over
        if (ball.y >= MAX_HEIGHT) {
            mvprintw(MAX_HEIGHT / 2, MAX_WIDTH / 2 - 5, "Game Over!");
            refresh();
            sleep(2);
            break; // Exit game
        }

        usleep(100000); // Control game speed
    }
    
    endwin(); // End ncurses
    return 0;
}