//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 8

char board[HEIGHT][WIDTH];
int paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
int ball_pos_x = WIDTH / 2, ball_pos_y = HEIGHT - 3;
int ball_dir_x = 1, ball_dir_y = -1; // Ball direction
int score = 0;

void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1) {
                board[i][j] = ' ';
            } else if (i < BRICK_ROWS && (j % 5 == 0)) {
                board[i][j] = '#'; // Brick
            } else if (i == HEIGHT - 2) {
                board[i][j] = ' '; // Empty line for paddle
            } else {
                board[i][j] = ' ';
            }
        }
    }
}

void draw_board() {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mvaddch(i, j, board[i][j]);
        }
    }
    mvprintw(HEIGHT, 0, "Score: %d", score);
    refresh();
}

void update_ball() {
    board[ball_pos_y][ball_pos_x] = ' ';
    ball_pos_x += ball_dir_x;
    ball_pos_y += ball_dir_y;

    if (ball_pos_x <= 0 || ball_pos_x >= WIDTH - 1) {
        ball_dir_x = -ball_dir_x; // Bounce off walls
    }
    if (ball_pos_y <= 0) {
        ball_dir_y = -ball_dir_y; // Bounce off top
    }
    if (ball_pos_y == HEIGHT - 1) {
        // Ball fell down
        ball_pos_x = WIDTH / 2;
        ball_pos_y = HEIGHT - 3;
        ball_dir_x = 1;
        ball_dir_y = -1; // Reset ball
    }

    // Paddle collision
    if (ball_pos_y == HEIGHT - 2 && ball_pos_x >= paddle_pos && ball_pos_x < paddle_pos + PADDLE_WIDTH) {
        ball_dir_y = -ball_dir_y;
        score++;
    }

    // Brick collision
    if (ball_pos_y < BRICK_ROWS) {
        if (board[ball_pos_y][ball_pos_x] == '#') {
            board[ball_pos_y][ball_pos_x] = ' ';
            ball_dir_y = -ball_dir_y;
            score++;
        }
    }

    board[ball_pos_y][ball_pos_x] = 'o'; // Draw ball
}

void move_paddle(int dir) {
    board[HEIGHT - 2][paddle_pos] = ' '; // Clear old paddle position
    paddle_pos += dir;

    if (paddle_pos < 0) {
        paddle_pos = 0;
    }
    if (paddle_pos > WIDTH - PADDLE_WIDTH) {
        paddle_pos = WIDTH - PADDLE_WIDTH;
    }

    for (int j = 0; j < PADDLE_WIDTH; j++) {
        board[HEIGHT - 2][paddle_pos + j] = '='; // Draw paddle
    }
}

int main() {
    srand(time(NULL));
    initscr();              // Initialize ncurses
    noecho();               // Don't echo input
    cbreak();              // Disable line buffering
    keypad(stdscr, TRUE);  // Enable arrow keys
    curs_set(0);           // Hide the cursor

    init_board();
    board[HEIGHT - 2][paddle_pos] = '='; // Initial paddle position
    board[ball_pos_y][ball_pos_x] = 'o'; // Initial ball position

    while (1) {
        draw_board();
        update_ball();

        int ch = getch();
        if (ch == KEY_LEFT) {
            move_paddle(-1);
        } else if (ch == KEY_RIGHT) {
            move_paddle(1);
        } else if (ch == 'q') {
            break; // Quit the game
        }

        usleep(100000); // Sleep to control speed
    }

    endwin(); // Close ncurses
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}