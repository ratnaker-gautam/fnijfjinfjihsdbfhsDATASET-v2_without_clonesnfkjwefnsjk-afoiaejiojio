//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10

char bricks[BRICK_ROWS][BRICK_COLS];
int paddle_x;
int ball_x, ball_y;
int ball_dir_x = 1, ball_dir_y = 1;

void initialize_game() {
    paddle_x = (WIDTH - PADDLE_WIDTH) / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j] = '#'; // Create a brick
        }
    }
}

void draw() {
    clear();
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j] == '#') {
                mvprintw(i + 1, j * 4 + 1, "#");
            }
        }
    }

    mvprintw(ball_y, ball_x, "O");
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvprintw(HEIGHT - 1, paddle_x + i, "=");
    }

    refresh();
}

void update_ball() {
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    // Check for collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dir_x *= -1; // Bounce off walls
    }
    if (ball_y <= 0) {
        ball_dir_y *= -1; // Bounce off the top
    }
    if (ball_y >= HEIGHT - 1) {
        endwin();
        printf("Game Over! You let the ball drop!\n");
        exit(0);
    }

    // Check for collision with paddle
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
        ball_dir_y *= -1; // Bounce off paddle
    }

    // Check for collision with bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j] == '#' && 
                ball_x >= j * 4 && ball_x < j * 4 + 4 && 
                ball_y == i + 1) {
                bricks[i][j] = ' '; // Remove the brick
                ball_dir_y *= -1; // Bounce off
            }
        }
    }
}

void move_paddle(int dir) {
    paddle_x += dir;
    if (paddle_x < 0) {
        paddle_x = 0;
    }
    if (paddle_x > WIDTH - PADDLE_WIDTH) {
        paddle_x = WIDTH - PADDLE_WIDTH;
    }
}

int main() {
    initscr();
    noecho();
    curs_set(FALSE);
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    srand(time(NULL));

    initialize_game();

    while (1) {
        draw();
        update_ball();

        int ch = getch();
        if (ch == KEY_LEFT) {
            move_paddle(-1);
        } else if (ch == KEY_RIGHT) {
            move_paddle(1);
        }
        usleep(100000); // Control the speed of the game
    }

    endwin();
    return 0;
}