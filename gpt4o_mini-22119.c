//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <curses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'
#define AI_PADDLE_CHAR '#'

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void setup(Paddle *player, Paddle *ai, Ball *ball) {
    player->x = 1;
    player->y = (HEIGHT / 2) - (PADDLE_HEIGHT / 2);
    ai->x = WIDTH - 2;
    ai->y = (HEIGHT / 2) - (PADDLE_HEIGHT / 2);
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
}

void draw(Paddle player, Paddle ai, Ball ball) {
    clear();

    // Draw paddles
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(player.y + i, player.x, PADDLE_CHAR);
        mvaddch(ai.y + i, ai.x, AI_PADDLE_CHAR);
    }

    // Draw ball
    mvaddch(ball.y, ball.x, BALL_CHAR);

    // Draw borders
    for (int i = 0; i < WIDTH; i++) {
        mvaddch(0, i, '-');
        mvaddch(HEIGHT, i, '-');
    }
    for (int i = 0; i <= HEIGHT; i++) {
        mvaddch(i, 0, '|');
        mvaddch(i, WIDTH - 1, '|');
    }

    refresh();
}

void move_ball(Ball *ball, int *ball_dir_x, int *ball_dir_y) {
    // Move ball by its direction
    ball->x += *ball_dir_x;
    ball->y += *ball_dir_y;

    // Ball collision with top and bottom walls
    if (ball->y <= 1 || ball->y >= HEIGHT - 1) {
        *ball_dir_y = -*ball_dir_y;
    }
}

void ai_move(Paddle *ai, Ball ball) {
    // Basic AI movement: follows the ball
    if (ball.y < ai->y) {
        ai->y--;
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y++;
    }

    // Keep AI paddle within boundaries
    if (ai->y < 1) ai->y = 1;
    if (ai->y > HEIGHT - PADDLE_HEIGHT - 1) ai->y = HEIGHT - PADDLE_HEIGHT - 1;
}

void player_move(Paddle *player) {
    int ch = getch();
    switch (ch) {
        case 'w':
            if (player->y > 1) player->y--;
            break;
        case 's':
            if (player->y < HEIGHT - PADDLE_HEIGHT - 1) player->y++;
            break;
        case 'q':
            endwin(); // Exit
            exit(0);
    }
}

int main() {
    Paddle player, ai;
    Ball ball;
    int ball_dir_x = 1, ball_dir_y = 1;

    initscr(); // Start curses mode
    noecho(); // Don't echo pressed keys
    curs_set(0); // Hide cursor
    keypad(stdscr, TRUE); // Enable special keys
    timeout(100); // Non-blocking for input

    setup(&player, &ai, &ball);

    while (1) {
        draw(player, ai, ball);
        move_ball(&ball, &ball_dir_x, &ball_dir_y);
        ai_move(&ai, ball);
        player_move(&player);

        // Ball collision with paddles
        if (ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
            ball_dir_x = 1;
        } else if (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
            ball_dir_x = -1;
        }

        // Reset ball if it goes offscreen
        if (ball.x <= 0 || ball.x >= WIDTH) {
            ball.x = WIDTH / 2;
            ball.y = HEIGHT / 2;
            ball_dir_x = (ball_dir_x < 0) ? 1 : -1;
        }

        usleep(50000); // Control the game speed
    }

    endwin(); // End curses mode
    return 0;
}