//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: cheerful
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 10
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10

// Game elements
char paddle[PADDLE_WIDTH];
char bricks[BRICK_ROWS][BRICK_COLS];
int paddle_x;
int ball_x, ball_y;
int ball_dx, ball_dy;
int score;

// Function declarations
void setup();
void draw();
void input();
void logic();
void draw_bricks();

int main() {
    setup();
    while (1) {
        draw();
        input();
        logic();
        if (ball_y >= HEIGHT) {
            break; // Game over
        }
    }
    endwin();
    printf("Game Over! Your score: %d\n", score);
    return 0;
}

void setup() {
    srand(time(NULL));
    initscr(); // Initialize the screen
    noecho(); // Don't echo input
    curs_set(0); // Hide cursor
    keypad(stdscr, TRUE); // Enable special keys
    timeout(100); // Non-blocking input
    clear();

    // Initialize paddle
    for (int i = 0; i < PADDLE_WIDTH; ++i) {
        paddle[i] = '#';
    }
    paddle_x = WIDTH / 2 - PADDLE_WIDTH / 2;

    // Initialize ball
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;
    ball_dx = 1; // Ball starts moving to the right
    ball_dy = -1; // Ball starts moving up

    // Initialize bricks
    for (int i = 0; i < BRICK_ROWS; ++i) {
        for (int j = 0; j < BRICK_COLS; ++j) {
            bricks[i][j] = '#'; // Create a brick
        }
    }
    score = 0;
}

void draw() {
    clear();
    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; ++i) {
        mvaddch(HEIGHT - 1, paddle_x + i, paddle[i]);
    }

    // Draw ball
    mvaddch(ball_y, ball_x, 'O');

    // Draw bricks
    draw_bricks();

    // Draw score
    mvprintw(0, 0, "Score: %d", score);
    refresh();
}

void draw_bricks() {
    for (int i = 0; i < BRICK_ROWS; ++i) {
        for (int j = 0; j < BRICK_COLS; ++j) {
            if (bricks[i][j] == '#') {
                mvaddch(i + 1, j, bricks[i][j]);
            }
        }
    }
}

void input() {
    int ch = getch();
    if (ch == KEY_LEFT && paddle_x > 0) {
        paddle_x--; // Move left
    } else if (ch == KEY_RIGHT && paddle_x < WIDTH - PADDLE_WIDTH) {
        paddle_x++; // Move right
    }
}

void logic() {
    // Move the ball
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Bounce off walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx *= -1; // Bounce horizontally
    }

    if (ball_y <= 0) {
        ball_dy *= -1; // Bounce vertically
    }

    // Check paddle collision
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
        ball_dy *= -1; // Bounce off paddle
    }

    // Check brick collision
    for (int i = 0; i < BRICK_ROWS; ++i) {
        for (int j = 0; j < BRICK_COLS; ++j) {
            if (bricks[i][j] == '#') {
                if (ball_x == j && ball_y == i + 1) {
                    bricks[i][j] = ' '; // Remove the brick
                    ball_dy *= -1; // Bounce off brick
                    score += 10; // Increase score
                }
            }
        }
    }
}