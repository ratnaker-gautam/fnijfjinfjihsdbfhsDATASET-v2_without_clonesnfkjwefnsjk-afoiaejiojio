//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: high level of detail
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BALL_SIZE 1
#define BRICK_ROWS 3
#define BRICK_COLUMNS 10

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int destroyed;
} Brick;

void initialize_bricks(Brick bricks[BRICK_ROWS][BRICK_COLUMNS]) {
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICK_COLUMNS; col++) {
            bricks[row][col].x = col * 4 + 1; // position each brick
            bricks[row][col].y = row + 1;
            bricks[row][col].destroyed = 0;    // bricks are initially not destroyed
        }
    }
}

void draw_bricks(Brick bricks[BRICK_ROWS][BRICK_COLUMNS]) {
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICK_COLUMNS; col++) {
            if (!bricks[row][col].destroyed) {
                mvprintw(bricks[row][col].y, bricks[row][col].x, "[XX]");
            }
        }
    }
}

void draw_paddle(Paddle paddle) {
    mvprintw(paddle.y, paddle.x, "[====]");
}

void draw_ball(Ball ball) {
    mvprintw(ball.y, ball.x, "o");
}

int check_collision(Ball *ball, Paddle paddle) {
    if (ball->y == paddle.y - 1 && 
        ball->x >= paddle.x && ball->x <= paddle.x + PADDLE_WIDTH) {
        return 1; // Ball hit paddle
    }
    return 0;
}

void check_brick_collision(Ball *ball, Brick bricks[BRICK_ROWS][BRICK_COLUMNS]) {
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICK_COLUMNS; col++) {
            if (!bricks[row][col].destroyed) {
                if (ball->y == bricks[row][col].y &&
                    ball->x >= bricks[row][col].x &&
                    ball->x < bricks[row][col].x + 3) {
                    ball->y = row; // Move the ball back
                    bricks[row][col].destroyed = 1; // Destroy brick
                    return;
                }
            }
        }
    }
}

void move_ball(Ball *ball, int *dx, int *dy) {
    ball->x += *dx;
    ball->y += *dy;

    // Bounce off walls
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        *dx = -*dx;
    }
    if (ball->y <= 0) {
        *dy = -*dy;
    }
}

void reset_game(Ball *ball, Paddle *paddle, Brick bricks[BRICK_ROWS][BRICK_COLUMNS]) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    paddle->x = (WIDTH - PADDLE_WIDTH) / 2;
    initialize_bricks(bricks);
}

int main() {
    initscr();               // Initialize ncurses
    noecho();                // Don't echo pressed keys
    curs_set(FALSE);         // Hide cursor
    keypad(stdscr, TRUE);    // Enable special keys
    nodelay(stdscr, TRUE);   // Don't block on getch()
    srand(time(0));          // Seed random number generator

    Ball ball;
    Paddle paddle;
    int dx = 1, dy = 1; // Ball direction
    Brick bricks[BRICK_ROWS][BRICK_COLUMNS];

    reset_game(&ball, &paddle, bricks);

    while (1) {
        clear(); // Clear the screen

        draw_bricks(bricks);
        draw_paddle(paddle);
        draw_ball(ball);

        int ch = getch();
        if (ch == KEY_LEFT && paddle.x > 0) {
            paddle.x -= 2; // Move left
        }
        if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) {
            paddle.x += 2; // Move right
        }

        // Move the ball
        move_ball(&ball, &dx, &dy);

        // Check for collisions
        if (check_collision(&ball, paddle)) {
            dy = -dy; // Bounce off paddle
        }
        if (ball.y >= HEIGHT) {
            reset_game(&ball, &paddle, bricks); // Reset on miss
        }

        check_brick_collision(&ball, bricks);

        refresh(); // Print everything on the screen
        usleep(50000); // Control ball speed
    }

    endwin(); // End ncurses mode
    return 0;
}