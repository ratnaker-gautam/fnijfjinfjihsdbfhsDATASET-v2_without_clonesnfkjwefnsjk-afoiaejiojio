//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: portable
#include <ncurses.h>
#include <unistd.h>

#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 24

typedef struct Paddle {
    int x, y;
} Paddle;

typedef struct Ball {
    int x, y;
    int dir_x, dir_y; // direction of ball movement
} Ball;

Paddle player, ai;
Ball ball;

void initialize_game() {
    player.x = 1;
    player.y = (SCREEN_HEIGHT - PADDLE_HEIGHT) / 2;

    ai.x = SCREEN_WIDTH - 2;
    ai.y = (SCREEN_HEIGHT - PADDLE_HEIGHT) / 2;

    ball.x = SCREEN_WIDTH / 2;
    ball.y = SCREEN_HEIGHT / 2;
    ball.dir_x = -1; // initial direction
    ball.dir_y = 1;
}

void draw_paddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(paddle.y + i, paddle.x, PADDLE_SYMBOL);
    }
}

void draw_ball(Ball b) {
    mvaddch(b.y, b.x, BALL_SYMBOL);
}

void erase_ball(Ball b) {
    mvaddch(b.y, b.x, ' ');
}

void move_ball() {
    ball.x += ball.dir_x;
    ball.y += ball.dir_y;

    // Check for collision with top and bottom walls
    if (ball.y <= 0 || ball.y >= SCREEN_HEIGHT - 1) {
        ball.dir_y *= -1; // Reverse direction
    }

    // Check for collision with paddles
    if (ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
        ball.dir_x *= -1; // Reverse direction
    }

    if (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
        ball.dir_x *= -1; // Reverse direction
    }

    // Check if ball is out of bounds
    if (ball.x < 0 || ball.x >= SCREEN_WIDTH) {
        // Reset ball to the center
        ball.x = SCREEN_WIDTH / 2;
        ball.y = SCREEN_HEIGHT / 2;
        ball.dir_x *= -1; // Change direction
    }
}

void move_ai() {
    if (ball.y < ai.y) {
        ai.y--;
    } else if (ball.y >= ai.y + PADDLE_HEIGHT) {
        ai.y++;
    }

    // Keep AI paddle within the screen
    if (ai.y < 0) {
        ai.y = 0;
    }
    if (ai.y > SCREEN_HEIGHT - PADDLE_HEIGHT) {
        ai.y = SCREEN_HEIGHT - PADDLE_HEIGHT;
    }
}

int main() {
    initscr(); // Start curses mode
    noecho();  // Don't echo input characters
    cbreak();  // Disable line buffering
    keypad(stdscr, TRUE); // Enable special keys to be captured
    curs_set(0); // Hide the cursor

    initialize_game();

    while (1) {
        clear(); // Clear screen

        // Handle player movement
        int ch = getch();
        if (ch == KEY_UP && player.y > 0) {
            player.y--;
        } else if (ch == KEY_DOWN && player.y < SCREEN_HEIGHT - PADDLE_HEIGHT) {
            player.y++;
        }

        move_ball();
        move_ai();

        // Draw everything
        draw_paddle(player);
        draw_paddle(ai);
        draw_ball(ball);

        refresh(); // Update the screen
        usleep(50000); // Control the game speed (50 milliseconds)
    }

    endwin(); // End curses mode
    return 0;
}