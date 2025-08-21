//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <ncurses.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BALL_CHAR 'O'
#define BLOCK_CHAR '#'
#define BRICK_ROWS 5
#define BRICK_COLS 10

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    char bricks[BRICK_ROWS][BRICK_COLS];
} Brick;

Ball init_ball() {
    Ball ball;
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = 1;  // Move right
    ball.dy = -1; // Move up
    return ball;
}

void init_bricks(Brick *brick) {
    for (int i = 0; i < BRICK_ROWS; i++)
        for (int j = 0; j < BRICK_COLS; j++)
            brick->bricks[i][j] = BLOCK_CHAR;
}

void draw_borders() {
    for (int i = 0; i < WIDTH; i++) {
        mvaddch(0, i, '-');
        mvaddch(HEIGHT - 1, i, '-');
    }
    for (int i = 1; i < HEIGHT - 1; i++) {
        mvaddch(i, 0, '|');
        mvaddch(i, WIDTH - 1, '|');
    }
}

void draw_ball(Ball ball) {
    mvaddch(ball.y, ball.x, BALL_CHAR);
}

void draw_bricks(Brick brick) {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (brick.bricks[i][j]) {
                mvaddch(i + 1, j + 1, brick.bricks[i][j]);
            }
        }
    }
}

void erase_ball(Ball ball) {
    mvaddch(ball.y, ball.x, ' ');
}

void erase_bricks(Brick *brick) {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (brick->bricks[i][j]) {
                mvaddch(i + 1, j + 1, ' ');
            }
        }
    }
}

void move_ball(Ball *ball) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->x <= 1 || ball->x >= WIDTH - 2) ball->dx *= -1; // Wall collision
    if (ball->y <= 1) ball->dy *= -1; // Ceiling collision
}

int check_collision(Ball *ball, Brick *brick) {
    if (ball->y >= HEIGHT - 2) return 0; // Missed the paddle

    int bx = ball->x - 1;
    int by = ball->y - 1;

    if (brick->bricks[by][bx] == BLOCK_CHAR) {
        brick->bricks[by][bx] = ' '; // Remove the brick
        ball->dy *= -1; // Bounce ball up
        return 1; // Collision occurred
    }

    return 0; // No collision
}

void paddle_input(int *paddle_x) {
    if (getch() == 'a' && *paddle_x > 1) (*paddle_x)--;  // Move left
    if (getch() == 'd' && *paddle_x < WIDTH - PADDLE_WIDTH - 1) (*paddle_x)++; // Move right
}

void draw_paddle(int paddle_x) {
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(HEIGHT - 1, paddle_x + i, '=');
    }
}

int main() {
    initscr(); // Start curses mode
    noecho(); // Don't echo input characters
    cbreak(); // React to keys immediately
    keypad(stdscr, TRUE); // Enable special keys
    curs_set(0); // Hide the cursor
    timeout(100); // Set getch() to wait for 100 milliseconds

    Ball ball = init_ball();
    Brick brick;
    init_bricks(&brick);
    int paddle_x = WIDTH / 2 - PADDLE_WIDTH / 2;

    while (1) {
        clear();
        draw_borders();
        draw_ball(ball);
        draw_bricks(brick);
        draw_paddle(paddle_x);
        refresh();

        erase_ball(ball);
        erase_bricks(&brick);

        paddle_input(&paddle_x);
        move_ball(&ball);
        
        if (!check_collision(&ball, &brick)) {
            if (ball.y >= HEIGHT - 2) break; // Game over
        }

        draw_ball(ball);
        draw_bricks(brick);
        draw_paddle(paddle_x);
    }

    endwin(); // End curses mode
    printf("Game Over! Final Ball Position: (%d,%d)\n", ball.x, ball.y);
    return 0;
}