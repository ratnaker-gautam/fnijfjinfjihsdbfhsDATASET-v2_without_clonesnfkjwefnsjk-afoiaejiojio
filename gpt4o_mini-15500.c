//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_WIDTH 3
#define BRICK_HEIGHT 1
#define NUM_BRICKS 10
#define INITIAL_BALL_DIRX 1
#define INITIAL_BALL_DIRY -1

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int dirX, dirY;
} Ball;

typedef struct {
    int x, y;
    int exists;
    char mystery[20];
} Brick;

void initializeBricks(Brick bricks[]) {
    const char* mysteries[NUM_BRICKS] = {
        "The Hound",
        "The Speckled",
        "A Study",
        "The Red-Headed",
        "The Musgrave",
        "The Dancing",
        "The Adventure",
        "The Valley",
        "The Final",
        "The Two"
    };

    for (int i = 0; i < NUM_BRICKS; i++) {
        bricks[i].x = i * BRICK_WIDTH + 1;
        bricks[i].y = 1;
        bricks[i].exists = 1;
        snprintf(bricks[i].mystery, sizeof(bricks[i].mystery), "%s", mysteries[i]);
    }
}

void drawPaddle(Paddle paddle) {
    mvprintw(HEIGHT - 2, paddle.x, "%*s", PADDLE_WIDTH, " ");
    mvprintw(HEIGHT - 2, paddle.x, "-------");
}

void drawBall(Ball ball) {
    mvprintw(ball.y, ball.x, "O");
}

void drawBricks(Brick bricks[]) {
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i].exists) {
            mvprintw(bricks[i].y, bricks[i].x, "%s", bricks[i].mystery);
        }
    }
}

void initGame(Paddle *paddle, Ball *ball, Brick bricks[]) {
    paddle->x = WIDTH / 2 - PADDLE_WIDTH / 2;
    ball->x = WIDTH / 2;
    ball->y = HEIGHT - 3;
    ball->dirX = INITIAL_BALL_DIRX;
    ball->dirY = INITIAL_BALL_DIRY;
    initializeBricks(bricks);
}

void updateBall(Ball *ball, Paddle paddle, Brick bricks[]) {
    ball->x += ball->dirX;
    ball->y += ball->dirY;

    // Ball collision with walls
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->dirX *= -1; // Reverse direction
    }
    if (ball->y <= 0) {
        ball->dirY *= -1; // Reverse direction
    }

    // Ball collision with paddle
    if (ball->y == HEIGHT - 2 && ball->x >= paddle.x && ball->x < paddle.x + PADDLE_WIDTH) {
        ball->dirY *= -1; // Reverse direction
    }

    // Ball collision with bricks
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i].exists) {
            if (ball->y == bricks[i].y && ball->x >= bricks[i].x && ball->x < bricks[i].x + BRICK_WIDTH) {
                ball->dirY *= -1; // Reverse direction
                bricks[i].exists = 0; // "Break" the brick
                break;
            }
        }
    }

    // If the ball falls below the paddle
    if (ball->y >= HEIGHT) {
        clear();
        mvprintw(HEIGHT / 2, (WIDTH / 2) - 10, "Game Over! You were defeated by mysteries!");
        refresh();
        sleep(2);
        exit(0);
    }
}

int main() {
    Paddle paddle;
    Ball ball;
    Brick bricks[NUM_BRICKS];

    initscr();              // Start NCurses mode
    noecho();               // Do not echo pressed keys
    cbreak();               // Line buffering disabled
    keypad(stdscr, TRUE);   // Enable special keys capture
    curs_set(FALSE);        // Hide cursor

    initGame(&paddle, &ball, bricks);

    while (1) {
        clear();
        drawBricks(bricks);
        drawPaddle(paddle);
        drawBall(ball);
        refresh();

        // Paddle movement
        int ch = getch();
        if (ch == KEY_LEFT && paddle.x > 0) {
            paddle.x -= 2;
        }
        if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) {
            paddle.x += 2;
        }

        updateBall(&ball, paddle, bricks);
        usleep(50000); // Control the game speed
    }

    endwin(); // End NCurses mode
    return 0;
}