//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: distributed
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>

#define WIDTH 60
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL 'O'
#define PADDLE '|'

typedef struct {
    int x, y;
    int dirX, dirY;
} Ball;

typedef struct {
    int x, y;
} Paddle;

Ball ball;
Paddle player, ai;

void init() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dirX = 1; // Moving right
    ball.dirY = 1; // Moving down

    player.x = 1; // Player paddle position
    player.y = (HEIGHT / 2) - (PADDLE_HEIGHT / 2);

    ai.x = WIDTH - 2; // AI paddle position
    ai.y = (HEIGHT / 2) - (PADDLE_HEIGHT / 2); 
}

void draw() {
    clear();

    mvaddch(ball.y, ball.x, BALL);
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(player.y + i, player.x, PADDLE);
        mvaddch(ai.y + i, ai.x, PADDLE);
    }

    refresh();
}

void update_ball() {
    ball.x += ball.dirX;
    ball.y += ball.dirY;

    // Collision with walls
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball.dirY *= -1; // Reverse direction on Y
    }

    // Paddle collision detection
    if (ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
        ball.dirX *= -1; // Reverse direction on X
    }
    if (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
        ball.dirX *= -1; // Reverse direction on X
    }

    // Reset ball if it goes out of bounds
    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        init();
    }
}

void update_ai() {
    // Basic AI: move paddle towards the ball's Y position
    if (ball.y < ai.y) {
        ai.y = ai.y - 1 >= 0 ? ai.y - 1 : ai.y; // Move up if not at top
    } else if (ball.y >= ai.y + PADDLE_HEIGHT) {
        ai.y = ai.y + 1 < HEIGHT - PADDLE_HEIGHT ? ai.y + 1 : ai.y; // Move down if not at bottom
    }
}

void move_player(int ch) {
    switch (ch) {
        case 'w':
            player.y = player.y - 1 >= 0 ? player.y - 1 : player.y; // Move up
            break;
        case 's':
            player.y = player.y + 1 < HEIGHT - PADDLE_HEIGHT ? player.y + 1 : player.y; // Move down
            break;
    }
}

int main() {
    initscr();
    noecho();
    cbreak();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    timeout(30); // Non-blocking input timeout

    init();

    while (1) {
        int ch = getch();
        move_player(ch);
        update_ai();
        update_ball();
        draw();
    }

    endwin();
    return 0;
}