//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: cheerful
#include <ncurses.h>
#include <unistd.h>

#define PADDLE_WIDTH 1
#define PADDLE_HEIGHT 5
#define WINDOW_WIDTH 50
#define WINDOW_HEIGHT 20

typedef struct {
    int x;
    int y;
} Paddle;

typedef struct {
    int x;
    int y;
    int dir_x;
    int dir_y;
} Ball;

void init() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(FALSE);
}

void draw_paddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(paddle.y + i, paddle.x, "|");
    }
}

void draw_ball(Ball ball) {
    mvprintw(ball.y, ball.x, "O");
}

int main() {
    init();

    Paddle player = {1, WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {WINDOW_WIDTH - 2, WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Ball ball = {WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, 1, 1};

    while (1) {
        clear();
        
        // Draw paddles
        draw_paddle(player);
        draw_paddle(ai);

        // Draw ball
        draw_ball(ball);

        // Move ball
        ball.x += ball.dir_x;
        ball.y += ball.dir_y;

        // Ball collision with top and bottom walls
        if (ball.y <= 0 || ball.y >= WINDOW_HEIGHT - 1) {
            ball.dir_y *= -1;  // Reverse Y direction
        }

        // Ball collision with paddles
        if (ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
            ball.dir_x *= -1;  // Reverse X direction for player paddle
        }
        if (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
            ball.dir_x *= -1;  // Reverse X direction for AI paddle
        }

        // AI paddle movement
        if (ball.y < ai.y) {
            ai.y--;
        } else if (ball.y > ai.y + PADDLE_HEIGHT - 1) {
            ai.y++;
        }

        // Player movement
        int ch = getch();
        if (ch == 'w' && player.y > 0) {
            player.y--;
        } else if (ch == 's' && player.y < WINDOW_HEIGHT - PADDLE_HEIGHT) {
            player.y++;
        }

        // Check if ball is out of bounds
        if (ball.x < 0 || ball.x >= WINDOW_WIDTH) {
            // Reset ball
            ball.x = WINDOW_WIDTH / 2;
            ball.y = WINDOW_HEIGHT / 2;
            ball.dir_x = 1;
            ball.dir_y = 1;
        }

        refresh();
        usleep(50000);
    }

    endwin();
    return 0;
}