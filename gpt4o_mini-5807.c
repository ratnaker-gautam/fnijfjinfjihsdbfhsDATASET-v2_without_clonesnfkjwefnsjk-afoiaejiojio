//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '='

int ball_x, ball_y, ball_dx, ball_dy;
int paddle_x;

void setup() {
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dx = 1;
    ball_dy = 1;
    paddle_x = (WIDTH - PADDLE_WIDTH) / 2;
}

void draw() {
    clear();
    
    // Draw the paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(HEIGHT - 2, paddle_x + i, PADDLE_SYMBOL);
    }
    
    // Draw the ball
    mvaddch(ball_y, ball_x, BALL_SYMBOL);
    
    // Display the score and instructions
    mvprintw(0, 0, "Use LEFT and RIGHT arrows to move the paddle.");
    mvprintw(1, 0, "Press 'q' to quit.");
    
    refresh();
}

void update() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Check for collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx; // Reverse ball direction
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy; // Reverse ball direction
    }
    
    // Check for collision with paddle
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
        ball_dy = -ball_dy;
    }

    // Reset ball if it goes below paddle
    if (ball_y >= HEIGHT) {
        setup(); // Reset game
    }
}

void handle_input() {
    int ch = getch();
    if (ch == KEY_LEFT && paddle_x > 0) {
        paddle_x--;
    } else if (ch == KEY_RIGHT && paddle_x < WIDTH - PADDLE_WIDTH) {
        paddle_x++;
    } else if (ch == 'q') {
        endwin(); // Quit game
        exit(0);
    }
}

int main() {
    initscr(); // Start ncurses mode
    noecho(); // Don't echo input
    cbreak(); // Disable line buffering
    keypad(stdscr, TRUE); // Enable special keys
    curs_set(0); // Hide cursor

    setup();

    while (1) {
        draw();
        handle_input();
        update();
        usleep(50000); // Control the speed of the game
    }

    endwin(); // End ncurses mode
    return 0;
}