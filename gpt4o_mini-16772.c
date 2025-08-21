//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define PADDLE_WIDTH 1
#define BALL_RADIUS 1

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int dirX, dirY;
} Ball;

Paddle player;
Paddle ai;
Ball ball;

void init_game() {
    player.x = 0;
    player.y = HEIGHT / 2 - 1;
    
    ai.x = WIDTH - PADDLE_WIDTH;
    ai.y = HEIGHT / 2 - 1;

    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dirX = 1;
    ball.dirY = 1;
}

void draw() {
    clear();
    
    // Draw player paddle
    for (int i = 0; i < 3; i++) {
        mvaddch(player.y + i, player.x, '|');
    }

    // Draw AI paddle
    for (int i = 0; i < 3; i++) {
        mvaddch(ai.y + i, ai.x, '|');
    }

    // Draw ball
    mvaddch(ball.y, ball.x, 'O');
    refresh();
}

void update_ai() {
    if (ball.y < ai.y) {
        ai.y = ai.y > 0 ? ai.y - 1 : 0;
    } else if (ball.y > ai.y + 2) {
        ai.y = ai.y < HEIGHT - 3 ? ai.y + 1 : HEIGHT - 3;
    }
}

void update_ball() {
    ball.x += ball.dirX;
    ball.y += ball.dirY;

    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball.dirY = -ball.dirY;  // Bounce off top/bottom
    }

    // Ball collision with paddles
    if (ball.x == player.x + PADDLE_WIDTH && ball.y >= player.y && ball.y <= player.y + 2) {
        ball.dirX = -ball.dirX;  // Bounce off player paddle
    }
    if (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y <= ai.y + 2) {
        ball.dirX = -ball.dirX;  // Bounce off AI paddle
    }

    // Ball out of bounds
    if (ball.x < 0 || ball.x >= WIDTH) {
        // Reset ball if it goes out of bounds
        ball.x = WIDTH / 2;
        ball.y = HEIGHT / 2;
        ball.dirX = -ball.dirX;
    }
}

int main() {
    initscr();            // Initialize ncurses
    cbreak();             // Disable line buffering
    noecho();             // Don't echo inputs
    keypad(stdscr, TRUE); // Enable special keys capture

    init_game();
    
    while (1) {
        int ch = getch(); // Get user input
        if (ch == 'q') break; // Quit the game

        // Move player paddle
        if (ch == KEY_UP && player.y > 0) {
            player.y--;
        }
        if (ch == KEY_DOWN && player.y < HEIGHT - 3) {
            player.y++;
        }

        update_ai();
        update_ball();
        draw();
        usleep(100000);  // Sleep for 100ms
    }

    endwin();  // End ncurses mode
    return 0;
}