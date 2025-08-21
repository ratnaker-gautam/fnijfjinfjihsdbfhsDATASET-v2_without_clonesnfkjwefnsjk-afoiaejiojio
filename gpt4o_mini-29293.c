//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'

typedef struct {
    int x, y;  // Position of paddle
} Paddle;

typedef struct {
    int x, y;   // Position of ball
    int dir_x, dir_y;  // Direction of ball movement
} Ball;

void init_game(WINDOW **win, Paddle *player, Paddle *ai, Ball *ball) {
    *win = initscr();
    noecho();
    cbreak();
    keypad(*win, TRUE);
    nodelay(*win, TRUE);
    curs_set(FALSE);
    
    player->x = 1;
    player->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    
    ai->x = WIDTH - 2;
    ai->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dir_x = 1;
    ball->dir_y = 1;
    srand(time(NULL));
}

void draw(WINDOW *win, Paddle *player, Paddle *ai, Ball *ball) {
    werase(win);
    
    // Draw paddles
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvwaddch(win, player->y + i, player->x, PADDLE_SYMBOL);
        mvwaddch(win, ai->y + i, ai->x, PADDLE_SYMBOL);
    }
    
    // Draw ball
    mvwaddch(win, ball->y, ball->x, BALL_SYMBOL);
    
    wrefresh(win);
}

void update_ball(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x += ball->dir_x;
    ball->y += ball->dir_y;

    // Ball collision with top and bottom walls
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dir_y *= -1;
    }
    
    // Ball collision with paddles
    if (ball->x == player->x + 1 && ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT) {
        ball->dir_x *= -1;
    } else if (ball->x == ai->x - 1 && ball->y >= ai->y && ball->y < ai->y + PADDLE_HEIGHT) {
        ball->dir_x *= -1;
    }

    // Reset ball if it goes out of bounds
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->dir_x = ball->dir_x < 0 ? 1 : -1; // Change direction
    }
}

void update_ai(Ball *ball, Paddle *ai) {
    // Simple AI logic: move AI paddle towards the ball
    if (ball->y < ai->y) {
        ai->y = ai->y > 0 ? ai->y - 1 : 0;
    } else if (ball->y >= ai->y + PADDLE_HEIGHT) {
        ai->y = ai->y < HEIGHT - PADDLE_HEIGHT ? ai->y + 1 : HEIGHT - PADDLE_HEIGHT;
    }
}

int main() {
    WINDOW *win;
    Paddle player, ai;
    Ball ball;

    init_game(&win, &player, &ai, &ball);

    while (1) {
        draw(win, &player, &ai, &ball);
        
        // Handle user input
        int ch = getch();
        if (ch == 'q') break; // Quit game
        if (ch == KEY_UP && player.y > 0) player.y--;
        if (ch == KEY_DOWN && player.y < HEIGHT - PADDLE_HEIGHT) player.y++;

        update_ball(&ball, &player, &ai);
        update_ai(&ball, &ai);
        usleep(50000); // Sleep to control game speed
    }

    endwin();
    return 0;
}