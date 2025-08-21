//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH  40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL 'O'
#define PADDLE ' '

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void initialize_game(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    player->x = 1;
    player->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai->x = WIDTH - 2;
    ai->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw(Ball *ball, Paddle *player, Paddle *ai) {
    clear();
    mvprintw(ball->y, ball->x, "%c", BALL);
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(player->y + i, player->x, "%c", PADDLE);
        mvprintw(ai->y + i, ai->x, "%c", PADDLE);
    }
    refresh();
}

void move_ball(Ball *ball, int *ball_dx, int *ball_dy) {
    ball->x += *ball_dx;
    ball->y += *ball_dy;

    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        *ball_dy *= -1; // Reverse y direction
    }
}

void move_ai(Paddle *ai, Ball *ball) {
    if (ball->y < ai->y) {
        ai->y = ai->y > 0 ? ai->y - 1 : 0;
    } else if (ball->y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y = ai->y < HEIGHT - PADDLE_HEIGHT ? ai->y + 1 : HEIGHT - PADDLE_HEIGHT;
    }
}

int check_collision(Ball *ball, Paddle *player, Paddle *ai) {
    // Player paddle collision
    if (ball->x == player->x + 1 &&
        ball->y >= player->y &&
        ball->y < player->y + PADDLE_HEIGHT) {
        return 1; // Collide with player paddle
    }
    // AI paddle collision
    if (ball->x == ai->x - 1 &&
        ball->y >= ai->y &&
        ball->y < ai->y + PADDLE_HEIGHT) {
        return -1; // Collide with AI paddle
    }
    return 0; // No collision
}

int main() {
    Ball ball;
    Paddle player, ai;
    int ball_dx = 1, ball_dy = 1;

    initscr();            // Start ncurses mode
    noecho();             // Don't echo input
    cbreak();             // Disable buffering
    keypad(stdscr, TRUE); // Enable special keys
    nodelay(stdscr, TRUE);// Don't block input
    curs_set(0);         // Hide cursor
    initialize_game(&ball, &player, &ai);

    while (1) {
        draw(&ball, &player, &ai);

        // Player movement
        int ch = getch();
        if (ch == 'w' && player.y > 0) {
            player.y--;
        } else if (ch == 's' && player.y < HEIGHT - PADDLE_HEIGHT) {
            player.y++;
        }

        move_ball(&ball, &ball_dx, &ball_dy);
        move_ai(&ai, &ball);

        int collision = check_collision(&ball, &player, &ai);
        if (collision == 1) {
            ball_dx = 1;  // Reflect ball upon player collision
        } else if (collision == -1) {
            ball_dx = -1; // Reflect ball upon AI collision
        }

        if (ball.x <= 0 || ball.x >= WIDTH - 1) {
            ball.x = WIDTH / 2;
            ball.y = HEIGHT / 2; // Reset ball position
            ball_dx = ball_dx < 0 ? 1 : -1; // Change direction randomly
        }

        usleep(50000); // Control speed
    }

    endwin(); // End ncurses mode
    return 0;
}