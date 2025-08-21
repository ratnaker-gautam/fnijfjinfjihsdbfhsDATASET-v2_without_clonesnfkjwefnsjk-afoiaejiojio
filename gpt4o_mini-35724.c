//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: scientific
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>

#define PADDLE_HEIGHT 3
#define PADDLE_WIDTH 1
#define BALL_CHAR 'O'
#define PLAYER_PADDLE 'P'
#define AI_PADDLE 'A'
#define HEIGHT 20
#define WIDTH 40
#define DELAY 50000

typedef struct {
    int y, x;
} Ball;

typedef struct {
    int y, x;
} Paddle;

void draw_border() {
    for (int i = 0; i < WIDTH; i++) {
        mvaddch(0, i, '-');
        mvaddch(HEIGHT - 1, i, '-');
    }
    for (int i = 0; i < HEIGHT; i++) {
        mvaddch(i, 0, '|');
        mvaddch(i, WIDTH - 1, '|');
    }
}

void draw_ball(Ball *ball) {
    mvaddch(ball->y, ball->x, BALL_CHAR);
}

void draw_paddle(Paddle *paddle, char type) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(paddle->y + i, paddle->x, type);
    }
}

void clear_paddle(Paddle *paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(paddle->y + i, paddle->x, ' ');
    }
}

void clear_ball(Ball *ball) {
    mvaddch(ball->y, ball->x, ' ');
}

void update_ai(Paddle *ai, Ball *ball) {
    if (ball->y < ai->y + PADDLE_HEIGHT / 2) {
        // Move AI paddle up
        if (ai->y > 1) {
            clear_paddle(ai);
            ai->y--;
            draw_paddle(ai, AI_PADDLE);
        }
    } else if (ball->y > ai->y + PADDLE_HEIGHT / 2) {
        // Move AI paddle down
        if (ai->y < HEIGHT - PADDLE_HEIGHT - 1) {
            clear_paddle(ai);
            ai->y++;
            draw_paddle(ai, AI_PADDLE);
        }
    }
}

int main() {
    initscr();
    cbreak();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    timeout(100);

    Paddle player = {HEIGHT / 2 - PADDLE_HEIGHT / 2, 1};
    Paddle ai = {HEIGHT / 2 - PADDLE_HEIGHT / 2, WIDTH - 2};
    Ball ball = {HEIGHT / 2, WIDTH / 2};
    int ball_dir_y = 1, ball_dir_x = 1;

    draw_border();
    draw_paddle(&player, PLAYER_PADDLE);
    draw_paddle(&ai, AI_PADDLE);
    draw_ball(&ball);

    while (1) {
        int ch = getch();

        clear_paddle(&player);
        if (ch == 'w' && player.y > 1) player.y--;
        if (ch == 's' && player.y < HEIGHT - PADDLE_HEIGHT - 1) player.y++;

        draw_paddle(&player, PLAYER_PADDLE);
        update_ai(&ai, &ball);

        clear_ball(&ball);
        ball.y += ball_dir_y;
        ball.x += ball_dir_x;

        if (ball.y == 1 || ball.y == HEIGHT - 2) ball_dir_y = -ball_dir_y;
        if (ball.x == 2 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) ball_dir_x = -ball_dir_x;
        if (ball.x == WIDTH - 3 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) ball_dir_x = -ball_dir_x;

        if (ball.x < 1 || ball.x > WIDTH - 2) break; // Game over

        draw_ball(&ball);
        usleep(DELAY);
    }

    endwin();
    return 0;
}