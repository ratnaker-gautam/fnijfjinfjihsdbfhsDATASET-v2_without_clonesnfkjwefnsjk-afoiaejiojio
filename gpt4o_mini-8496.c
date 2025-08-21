//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y, dirX, dirY;
} Ball;

void init();
void draw(Ball ball, Paddle player, Paddle ai);
void input(Paddle *player);
void update_ball(Ball *ball, Paddle player, Paddle ai);
void update_ai(Paddle *ai, Ball ball);

int main() {
    init();
    Paddle player = {1, HEIGHT / 2}; // Player paddles on the left
    Paddle ai = {WIDTH - 2, HEIGHT / 2}; // AI paddles on the right
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1}; // Start in the center

    while (1) {
        clear();
        draw(ball, player, ai);
        input(&player);
        update_ball(&ball, player, ai);
        update_ai(&ai, ball);
        refresh();
        usleep(100000); // Sleep for a short duration
    }

    endwin();
    return 0;
}

void init() {
    initscr();            // Initialize the window
    cbreak();             // Line buffering disabled
    noecho();             // Don't echo pressed keys
    keypad(stdscr, TRUE); // Enable special keys capturing
    nodelay(stdscr, TRUE);// Don't block on getch
    curs_set(0);         // Hide the cursor
}

void draw(Ball ball, Paddle player, Paddle ai) {
    mvprintw(ball.y, ball.x, "O"); // Draw the ball
    for (int i = -1; i <= 1; i++) {
        mvprintw(player.y + i, player.x, "|"); // Draw player paddle
        mvprintw(ai.y + i, ai.x, "|"); // Draw AI paddle
    }
    mvprintw(0, 0, "Use W/S to move up and down. Ctrl+C to exit.");
}

void input(Paddle *player) {
    int ch = getch();
    if (ch == 'w' && player->y > 1) {
        player->y--;
    } else if (ch == 's' && player->y < HEIGHT - 2) {
        player->y++;
    }
}

void update_ball(Ball *ball, Paddle player, Paddle ai) {
    // Update ball position
    ball->x += ball->dirX;
    ball->y += ball->dirY;

    // Ball collision with top and bottom walls
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dirY = -ball->dirY; // Reverse direction
    }

    // Ball collision with paddles
    if ((ball->x == player.x && ball->y >= player.y - 1 && ball->y <= player.y + 1) ||
        (ball->x == ai.x && ball->y >= ai.y - 1 && ball->y <= ai.y + 1)) {
        ball->dirX = -ball->dirX; // Reverse direction
    }

    // Ball out of bounds logic
    if (ball->x < 0 || ball->x >= WIDTH) {
        ball->x = WIDTH / 2;  // Reset to center
        ball->y = HEIGHT / 2; // Reset to center
        ball->dirX = (ball->dirX < 0) ? 1 : -1; // Reset direction
    }
}

void update_ai(Paddle *ai, Ball ball) {
    // AI logic: Follow the ball
    if (ball.y < ai->y && ai->y > 1) {
        ai->y--;
    } else if (ball.y > ai->y + 1 && ai->y < HEIGHT - 2) {
        ai->y++;
    }
}