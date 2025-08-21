//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20

typedef struct {
    int x, y;
    int dir_x, dir_y;
} Ball;

typedef struct {
    int x, y;
    int score;
} Paddle;

void init_game(Ball *ball, Paddle *player, Paddle *opponent) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dir_x = (rand() % 2 == 0) ? 1 : -1;
    ball->dir_y = (rand() % 2 == 0) ? 1 : -1;

    player->x = 1;
    player->y = HEIGHT / 2;
    player->score = 0;

    opponent->x = WIDTH - 2;
    opponent->y = HEIGHT / 2;
    opponent->score = 0;
}

void draw_game(Ball *ball, Paddle *player, Paddle *opponent) {
    clear();
    for (int i = 0; i < WIDTH + 2; i++) {
        mvprintw(0, i, "#");
        mvprintw(HEIGHT + 1, i, "#");
    }

    for (int i = 1; i <= HEIGHT; i++) {
        mvprintw(i, 0, "#");
        mvprintw(i, WIDTH + 1, "#");
    }

    mvprintw(ball->y + 1, ball->x + 1, "O");
    mvprintw(player->y + 1, player->x + 1, "|");
    mvprintw(opponent->y + 1, opponent->x + 1, "|");

    mvprintw(1, WIDTH / 2 - 5, "Score: P1 %d | P2 %d", player->score, opponent->score);
    refresh();
}

void move_ball(Ball *ball, Paddle *player, Paddle *opponent) {
    ball->x += ball->dir_x;
    ball->y += ball->dir_y;

    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dir_y *= -1;
    }
    
    if (ball->x <= 0) {
        opponent->score++;
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->dir_x = (rand() % 2 == 0) ? 1 : -1;
        ball->dir_y = (rand() % 2 == 0) ? 1 : -1;
    } else if (ball->x >= WIDTH - 1) {
        player->score++;
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->dir_x = (rand() % 2 == 0) ? 1 : -1;
        ball->dir_y = (rand() % 2 == 0) ? 1 : -1;
    }

    if (ball->x == player->x + 1 && ball->y >= player->y - 1 && ball->y <= player->y + 1) {
        ball->dir_x *= -1;
    } else if (ball->x == opponent->x - 1 && ball->y >= opponent->y - 1 && ball->y <= opponent->y + 1) {
        ball->dir_x *= -1;
    }
}

void move_opponent(Ball *ball, Paddle *opponent) {
    if (ball->y < opponent->y) {
        opponent->y--;
    } else if (ball->y > opponent->y) {
        opponent->y++;
    }

    // Keep opponent paddle within bounds
    if (opponent->y < 1) {
        opponent->y = 1;
    } else if (opponent->y > HEIGHT - 2) {
        opponent->y = HEIGHT - 2;
    }
}

int main() {
    srand(time(NULL));
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(FALSE);

    Ball ball;
    Paddle player, opponent;
    init_game(&ball, &player, &opponent);

    while (1) {
        draw_game(&ball, &player, &opponent);
        move_ball(&ball, &player, &opponent);

        // Player controls
        int ch = getch();
        if (ch == 'q') break; // Quit on 'q'
        else if (ch == KEY_UP && player.y > 1) player.y--;
        else if (ch == KEY_DOWN && player.y < HEIGHT - 2) player.y++;

        move_opponent(&ball, &opponent);
        usleep(50000); // Control game speed
    }

    endwin();
    return 0;
}