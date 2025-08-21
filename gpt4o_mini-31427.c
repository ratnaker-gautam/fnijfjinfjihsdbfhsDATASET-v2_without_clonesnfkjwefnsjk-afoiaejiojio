//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: brave
#include <stdio.h>
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'
#define WINDOW_WIDTH 50
#define WINDOW_HEIGHT 20

typedef struct {
    int x, y;
    int dir_x, dir_y;
} Ball;

typedef struct {
    int y;
} Paddle;

void initialize_game(WINDOW* win, Paddle* player, Paddle* opponent, Ball* ball) {
    player->y = WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2;
    opponent->y = WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ball->x = WINDOW_WIDTH / 2;
    ball->y = WINDOW_HEIGHT / 2;
    ball->dir_x = 1; // moving right
    ball->dir_y = 1; // moving down
}

void draw_ball(WINDOW* win, Ball* ball) {
    mvwprintw(win, ball->y, ball->x, "%c", BALL_SYMBOL);
}

void draw_paddle(WINDOW* win, Paddle* paddle, int x) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvwprintw(win, paddle->y + i, x, "%c", PADDLE_SYMBOL);
    }
}

void erase_ball(WINDOW* win, Ball* ball) {
    mvwprintw(win, ball->y, ball->x, " ");
}

void erase_paddle(WINDOW* win, Paddle* paddle, int x) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvwprintw(win, paddle->y + i, x, " ");
    }
}

void move_ball(Ball* ball) {
    ball->x += ball->dir_x;
    ball->y += ball->dir_y;
}

void update_ai(Paddle* opponent, Ball* ball) {
    if (ball->y < opponent->y) {
        opponent->y--;
    } else if (ball->y > opponent->y + PADDLE_HEIGHT - 1) {
        opponent->y++;
    }
}

int check_ball_collision(Ball* ball, Paddle* paddle) {
    if (ball->x == 1 && ball->y >= paddle->y && ball->y < paddle->y + PADDLE_HEIGHT) {
        ball->dir_x *= -1; // bounce back
        return 1;
    }
    return 0;
}

int main() {
    initscr();
    noecho();
    cbreak();
    timeout(100);
    keypad(stdscr, TRUE);
    
    Paddle player, opponent;
    Ball ball;
    WINDOW* win = newwin(WINDOW_HEIGHT, WINDOW_WIDTH, 0, 0);
    
    initialize_game(win, &player, &opponent, &ball);

    while (1) {
        erase_ball(win, &ball);
        erase_paddle(win, &player, 0);
        erase_paddle(win, &opponent, WINDOW_WIDTH - 1);
        
        move_ball(&ball);
        update_ai(&opponent, &ball);
        
        if (ball.y <= 0 || ball.y >= WINDOW_HEIGHT - 1) {
            ball.dir_y *= -1; // bounce off top/bottom
        }

        if (check_ball_collision(&ball, &player) || check_ball_collision(&ball, &opponent)) {
            // Do nothing, collision handled
        }

        if (ball.x < 0 || ball.x >= WINDOW_WIDTH) {
            break; // Ball is out of bounds, end game
        }

        draw_ball(win, &ball);
        draw_paddle(win, &player, 0);
        draw_paddle(win, &opponent, WINDOW_WIDTH - 1);
        
        wrefresh(win);
        
        int ch = getch();
        if (ch == 'q') {
            break; // quit game
        } else if (ch == KEY_UP && player.y > 0) {
            player.y--; // move paddle up
        } else if (ch == KEY_DOWN && player.y < WINDOW_HEIGHT - PADDLE_HEIGHT) {
            player.y++; // move paddle down
        }
    }

    delwin(win);
    endwin();
    return 0;
}