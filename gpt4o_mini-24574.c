//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '#'

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void initializeGame(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    player->x = 1;
    player->y = (HEIGHT / 2) - (PADDLE_HEIGHT / 2);
    ai->x = WIDTH - 2;
    ai->y = (HEIGHT / 2) - (PADDLE_HEIGHT / 2);
}

void drawGame(Ball *ball, Paddle *player, Paddle *ai) {
    clear();
    mvprintw(ball->y, ball->x, "%c", BALL_SYMBOL);
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(player->y + i, player->x, "%c", PADDLE_SYMBOL);
        mvprintw(ai->y + i, ai->x, "%c", PADDLE_SYMBOL);
    }
    refresh();
}

void moveBall(Ball *ball, int *ball_dx, int *ball_dy, Paddle *player, Paddle *ai) {
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        *ball_dy = -(*ball_dy);
    }

    if (ball->x == player->x + 1 && ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT) {
        *ball_dx = -(*ball_dx);
    }

    if (ball->x == ai->x - 1 && ball->y >= ai->y && ball->y < ai->y + PADDLE_HEIGHT) {
        *ball_dx = -(*ball_dx);
    }

    ball->x += *ball_dx;
    ball->y += *ball_dy;
}

void moveAI(Ball *ball, Paddle *ai) {
    if (ball->y < ai->y) {
        ai->y--;
    } else if (ball->y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y++;
    }
    // Keep AI paddle within the game field
    if (ai->y < 0) ai->y = 0;
    if (ai->y > HEIGHT - PADDLE_HEIGHT) ai->y = HEIGHT - PADDLE_HEIGHT;
}

int main() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    Ball ball;
    Paddle player, ai;
    int ball_dx = 1, ball_dy = 1;
    
    initializeGame(&ball, &player, &ai);

    while (1) {
        drawGame(&ball, &player, &ai);
        
        int ch = getch();
        switch (ch) {
            case 'w': player.y--; break; // Move player up
            case 's': player.y++; break; // Move player down
            case 'q': endwin(); exit(0); // Quit the game
        }
        
        // Keep player paddle within the game field
        if (player.y < 0) player.y = 0;
        if (player.y > HEIGHT - PADDLE_HEIGHT) player.y = HEIGHT - PADDLE_HEIGHT;

        moveAI(&ball, &ai);
        moveBall(&ball, &ball_dx, &ball_dy, &player, &ai);

        usleep(50000); // Control the game speed
    }

    endwin();
    return 0;
}