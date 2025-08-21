//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 8
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '='
#define BRICK_SYMBOL '#'
#define NUM_BRICKS 20

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int status; // 1 = active, 0 = broken
} Brick;

Brick bricks[NUM_BRICKS];
Ball ball;
Paddle paddle;

void init_game() {
    // Initialize ball
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 3;
    ball.dx = 1;
    ball.dy = -1;

    // Initialize paddle
    paddle.x = (WIDTH - PADDLE_WIDTH) / 2;
    paddle.y = HEIGHT - 1;

    // Initialize bricks
    for (int i = 0; i < NUM_BRICKS; i++) {
        bricks[i].x = (i % 10) * 4 + 1;
        bricks[i].y = (i / 10) + 1;
        bricks[i].status = 1; // active
    }
}

void draw() {
    clear();
    // Draw bricks
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i].status) {
            mvaddch(bricks[i].y, bricks[i].x, BRICK_SYMBOL);
        }
    }

    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(paddle.y, paddle.x + i, PADDLE_SYMBOL);
    }

    // Draw ball
    mvaddch(ball.y, ball.x, BALL_SYMBOL);
    
    printw("Use Left/Right Arrow keys to move the paddle. Press 'q' to quit.\n");
    refresh();
}

void update() {
    // Move the ball
    ball.x += ball.dx;
    ball.y += ball.dy;

    // Bounce off walls
    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        ball.dx *= -1;
    }
    
    if (ball.y <= 0) {
        ball.dy *= -1;
    }
    
    // Paddle collision
    if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
        ball.dy *= -1;
    }

    // Brick collision
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i].status && ball.y == bricks[i].y && ball.x >= bricks[i].x && ball.x < bricks[i].x + 4) {
            bricks[i].status = 0; // Mark brick as broken
            ball.dy *= -1; // Reverse ball direction
            break;
        }
    }

    // Lost condition
    if (ball.y >= HEIGHT) {
        printw("Game Over! You lost the ball!\n");
        refresh();
        sleep(2);
        exit(0);
    }
}

void input() {
    int ch = getch();
    if (ch == KEY_LEFT && paddle.x > 0) {
        paddle.x -= 2; // Move paddle left
    } else if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) {
        paddle.x += 2; // Move paddle right
    } else if (ch == 'q') {
        endwin();
        exit(0);
    }
}

int main() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE); // Enable arrow keys
    nodelay(stdscr, TRUE); // Don't wait for input
    
    init_game();

    while (1) {
        draw();
        input();
        update();
        usleep(50000); // Control game speed
    }

    endwin();
    return 0;
}