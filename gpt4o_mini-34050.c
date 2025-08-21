//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7 
#define BRICK_ROWS 5
#define BRICK_COLS 10

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int hit;
} Brick;

Ball ball;
Paddle paddle;
Brick bricks[BRICK_ROWS][BRICK_COLS];

void initialize_game() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    
    paddle.x = (WIDTH - PADDLE_WIDTH) / 2;
    paddle.y = HEIGHT - 1;

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].x = j * 4 + 3;
            bricks[i][j].y = i + 1;
            bricks[i][j].hit = 0;
        }
    }
}

void draw_elements() {
    clear();
    // Draw the bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (!bricks[i][j].hit) {
                mvprintw(bricks[i][j].y, bricks[i][j].x, "#");
            }
        }
    }

    // Draw the paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvprintw(paddle.y, paddle.x + i, "=");
    }

    // Draw the ball
    mvprintw(ball.y, ball.x, "o");
    refresh();
}

void move_ball(int *dx, int *dy) {
    ball.x += *dx;
    ball.y += *dy;

    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        *dx = -(*dx);
    }
    if (ball.y <= 0) {
        *dy = -(*dy);
    }
    if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
        *dy = -(*dy);
    }
    if (ball.y >= HEIGHT) {
        endwin();
        exit(0); // Game over
    }

    // Check for collision with bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (!bricks[i][j].hit && ball.y == bricks[i][j].y && ball.x >= bricks[i][j].x && 
                ball.x < bricks[i][j].x + 4) {
                bricks[i][j].hit = 1;
                *dy = -(*dy);
            }
        }
    }
}

void process_input() {
    int ch = getch();
    if (ch == KEY_LEFT && paddle.x > 0) {
        paddle.x--;
    } else if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) {
        paddle.x++;
    }
}

int main() {
    initscr(); // Start curses mode
    noecho(); // Don't echo pressed keys
    cbreak(); // Disable line buffering
    keypad(stdscr, TRUE); // Enable arrow keys
    curs_set(FALSE); // Hide cursor

    srand(time(NULL));
    initialize_game();

    int dx = 1, dy = 1; // Initial ball direction
    while (1) {
        process_input();
        move_ball(&dx, &dy);
        draw_elements();
        usleep(50000); // Control game speed
    }

    endwin(); // End curses mode
    return 0;
}