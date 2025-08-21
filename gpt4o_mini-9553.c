//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Donald Knuth
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y, dirX, dirY; // Ball's position and direction
} Ball;

Paddle playerPaddle, aiPaddle;
Ball ball;

void init_game() {
    initscr(); // Initialize the ncurses screen
    noecho(); // Do not print typed characters
    cbreak(); // Disable line buffering
    keypad(stdscr, TRUE); // Enable special keys
    nodelay(stdscr, TRUE); // Do not wait for input
    curs_set(0); // Hide the cursor

    playerPaddle.x = 1;
    playerPaddle.y = HEIGHT / 2 - 2;

    aiPaddle.x = WIDTH - 2;
    aiPaddle.y = HEIGHT / 2 - 2;

    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dirX = 1;
    ball.dirY = 1;
}

void draw() {
    clear();

    // Draw paddles
    for (int i = 0; i < 4; i++) {
        mvprintw(playerPaddle.y + i, playerPaddle.x, "#");
        mvprintw(aiPaddle.y + i, aiPaddle.x, "#");
    }

    // Draw ball
    mvprintw(ball.y, ball.x, "O");

    // Refresh the screen
    refresh();
}

void update(int ch) {
    // Move player paddle
    if (ch == KEY_UP && playerPaddle.y > 0) {
        playerPaddle.y--;
    } else if (ch == KEY_DOWN && playerPaddle.y < HEIGHT - 4) {
        playerPaddle.y++;
    }

    // Move AI paddle
    if (ball.y < aiPaddle.y) {
        aiPaddle.y--;
    } else if (ball.y > aiPaddle.y + 3) {
        aiPaddle.y++;
    }

    // Move ball
    ball.x += ball.dirX;
    ball.y += ball.dirY;

    // Ball collision with top and bottom
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball.dirY = -ball.dirY;
    }

    // Ball collision with paddles
    if (ball.x == playerPaddle.x + 1 && ball.y >= playerPaddle.y && ball.y < playerPaddle.y + 4) {
        ball.dirX = -ball.dirX;
    } else if (ball.x == aiPaddle.x - 1 && ball.y >= aiPaddle.y && ball.y < aiPaddle.y + 4) {
        ball.dirX = -ball.dirX;
    }

    // Ball out of bounds
    if (ball.x < 0 || ball.x >= WIDTH) {
        ball.x = WIDTH / 2;
        ball.y = HEIGHT / 2;
        ball.dirX = -ball.dirX; // Reset ball direction
    }
}

int main() {
    init_game();
    int ch;
    while (1) {
        draw();
        ch = getch(); // Get user input

        update(ch);
        usleep(100000); // Sleep for a while to slow down the game
    }

    endwin(); // End ncurses mode
    return 0;
}