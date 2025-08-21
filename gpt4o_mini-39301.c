//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL '^'

typedef struct {
    int x, y;       // Ball position
    int dir_x, dir_y; // Ball direction
} Ball;

typedef struct {
    int x, y;       // Paddle position
} Paddle;

void init_game(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dir_x = 1;
    ball->dir_y = 1;

    player->x = 1;  // Player paddle starts on the left
    player->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    ai->x = WIDTH - 2; // AI paddle starts on the right
    ai->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw(Ball *ball, Paddle *player, Paddle *ai) {
    clear();
    
    // Draw ball
    mvaddch(ball->y, ball->x, BALL);

    // Draw player paddle
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(player->y + i, player->x, '|');
    }

    // Draw AI paddle
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(ai->y + i, ai->x, '|');
    }

    refresh();
}

void move_ball(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x += ball->dir_x;
    ball->y += ball->dir_y;

    // Ball collision with top and bottom walls
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dir_y *= -1; // Reverse direction
    }

    // Ball collision with player paddle
    if (ball->x == player->x + PADDLE_WIDTH &&
        ball->y >= player->y && 
        ball->y < player->y + PADDLE_HEIGHT) {
        ball->dir_x *= -1; // Reverse direction
    }

    // Ball collision with AI paddle
    if (ball->x == ai->x - 1 &&
        ball->y >= ai->y && 
        ball->y < ai->y + PADDLE_HEIGHT) {
        ball->dir_x *= -1; // Reverse direction
    }

    // Check for scoring
    if (ball->x < 0 || ball->x >= WIDTH) {
        ball->x = WIDTH / 2; // Reset ball to center
        ball->y = HEIGHT / 2;
    }
}

void move_ai(Ball *ball, Paddle *ai) {
    // Simple AI: move paddle towards ball
    if (ball->y < ai->y) {
        if (ai->y > 0) ai->y--;
    } else if (ball->y > ai->y + PADDLE_HEIGHT - 1) {
        if (ai->y < HEIGHT - PADDLE_HEIGHT) ai->y++;
    }
}

int main() {
    Ball ball;
    Paddle player, ai;

    initscr(); // Start ncurses
    cbreak(); // Disable line buffering
    noecho(); // Don't echo user input
    keypad(stdscr, TRUE); // Enable arrow keys
    timeout(100); // Set timeout for getch()

    init_game(&ball, &player, &ai);

    while (1) {
        draw(&ball, &player, &ai);
        move_ball(&ball, &player, &ai);
        move_ai(&ball, &ai);

        int ch = getch();
        if (ch == 'q') break; // Quit on 'q'
        
        // Move player paddle
        if (ch == KEY_UP) {
            if (player.y > 0) player.y--;
        } else if (ch == KEY_DOWN) {
            if (player.y < HEIGHT - PADDLE_HEIGHT) player.y++;
        }
    }

    endwin(); // End ncurses mode
    return 0;
}