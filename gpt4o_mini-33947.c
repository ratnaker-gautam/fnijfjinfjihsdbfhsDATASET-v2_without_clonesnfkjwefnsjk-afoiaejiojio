//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: careful
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_SIZE 1
#define WIDTH 80
#define HEIGHT 24

typedef struct {
    int x, y;
    int velocity_x, velocity_y;
} Ball;

typedef struct {
    int y;
} Paddle;

void init_game(WINDOW **win, Paddle *player, Paddle *ai, Ball *ball) {
    *win = initscr(); // Initialize the window
    noecho(); // Don't echo pressed keys
    cbreak(); // Disable line buffering
    keypad(*win, TRUE); // Enable function keys
    nodelay(*win, TRUE); // Make getch non-blocking

    player->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->velocity_x = 1; // Moving right
    ball->velocity_y = 1; // Moving down
}

void draw(WINDOW *win, Paddle player, Paddle ai, Ball ball) {
    wclear(win);

    // Draw paddles
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvwaddch(win, player.y + i, 1, '|');
        mvwaddch(win, ai.y + i, WIDTH - 2, '|');
    }

    // Draw ball
    mvwaddch(win, ball.y, ball.x, 'O');

    wrefresh(win);
}

void update_ball(Ball *ball, Paddle player, Paddle ai) {
    ball->x += ball->velocity_x;
    ball->y += ball->velocity_y;

    // Check for paddle collisions
    if (ball->x == 2 && ball->y >= player.y && ball->y < player.y + PADDLE_HEIGHT) {
        ball->velocity_x = -ball->velocity_x;
    }

    if (ball->x == WIDTH - 3 && ball->y >= ai.y && ball->y < ai.y + PADDLE_HEIGHT) {
        ball->velocity_x = -ball->velocity_x;
    }

    // Check for wall collisions
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->velocity_y = -ball->velocity_y;
    }
}

void move_ai(Ball ball, Paddle *ai) {
    if (ball.velocity_x > 0) {
        // AI moves only if ball is approaching
        if (ball.y < ai->y) {
            ai->y--;
        } else if (ball.y >= ai->y + PADDLE_HEIGHT) {
            ai->y++;
        }
    }
}

void move_player(Paddle *player, int direction) {
    if (direction == KEY_UP && player->y > 0) {
        player->y--;
    } else if (direction == KEY_DOWN && player->y < HEIGHT - PADDLE_HEIGHT) {
        player->y++;
    }
}

void cleanup(WINDOW *win) {
    endwin();
}

int main() {
    WINDOW *win;
    Paddle player, ai;
    Ball ball;

    srand(time(NULL));
    init_game(&win, &player, &ai, &ball);

    while (1) {
        int ch = getch();
        move_player(&player, ch);
        move_ai(ball, &ai);
        update_ball(&ball, player, ai);
        draw(win, player, ai, ball);

        usleep(50000); // Control game speed
    }

    cleanup(win);
    return 0;
}