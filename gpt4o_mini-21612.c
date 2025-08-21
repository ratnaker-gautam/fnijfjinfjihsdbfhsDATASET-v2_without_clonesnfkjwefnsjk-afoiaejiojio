//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: ultraprecise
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

char board[HEIGHT][WIDTH];
int paddle_x, ball_x, ball_y, ball_dx, ball_dy;
int bricks[BRICK_ROWS][BRICK_COLS];

void initialize();
void draw();
void update();
void game_over();
void check_collision();
void reset_ball();

int main() {
    srand(time(NULL));
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    timeout(100); // Update every 100 milliseconds

    initialize();

    while (1) {
        clear();
        draw();
        update();
        check_collision();

        if (ball_y >= HEIGHT - 1) {
            game_over();
            break;
        }

        if (getch() == KEY_LEFT && paddle_x > 0) {
            paddle_x--;
        } else if (getch() == KEY_RIGHT && paddle_x < WIDTH - PADDLE_WIDTH) {
            paddle_x++;
        }
    }

    endwin();
    return 0;
}

void initialize() {
    paddle_x = WIDTH / 2 - PADDLE_WIDTH / 2;
    ball_x = paddle_x + PADDLE_WIDTH / 2;
    ball_y = HEIGHT - 2;
    ball_dx = 1;
    ball_dy = -1;

    // Initialize bricks
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            bricks[r][c] = 1; // 1 means brick exists
        }
    }
}

void draw() {
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            if (r == HEIGHT - 1) {
                mvaddch(r, c, '-'); // Bottom border
            } else if (r == 0) {
                mvaddch(r, c, '-'); // Top border
            } else if (c == 0 || c == WIDTH - 1) {
                mvaddch(r, c, '|'); // Side borders
            } else {
                mvaddch(r, c, ' '); // Empty space
            }
        }
    }

    // Draw bricks
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            if (bricks[r][c]) {
                mvaddch(1 + r, 2 + c * 3, '#'); // Draw bricks with #
            }
        }
    }

    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(HEIGHT - 1, paddle_x + i, '=');
    }

    // Draw ball
    mvaddch(ball_y, ball_x, 'O');
}

void update() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Ball collision with walls
    if (ball_x <= 1 || ball_x >= WIDTH - 2) {
        ball_dx = -ball_dx; // Bounce off the wall
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy; // Bounce off the ceiling
    }
}

void check_collision() {
    // Ball collision with paddle
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
        ball_dy = -ball_dy; // Bounce off paddle
    }

    // Ball collision with bricks
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            if (bricks[r][c]) {
                if (ball_y == 1 + r && ball_x >= 2 + c * 3 && ball_x < 5 + c * 3) {
                    ball_dy = -ball_dy; // Bounce off brick
                    bricks[r][c] = 0; // Remove brick
                }
            }
        }
    }
}

void game_over() {
    clear();
    mvprintw(HEIGHT / 2, (WIDTH - 10) / 2, "GAME OVER");
    mvprintw(HEIGHT / 2 + 1, (WIDTH - 20) / 2, "Press any key to exit...");
    refresh();
    getch();
}