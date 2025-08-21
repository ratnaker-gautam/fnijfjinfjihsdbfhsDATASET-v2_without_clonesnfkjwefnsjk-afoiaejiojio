//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: dynamic
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>

#define WIDTH 50
#define HEIGHT 20
#define PADDLE_HEIGHT 5
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void init();
void draw(Ball ball, Paddle player, Paddle ai);
void update_ball(Ball* ball, Paddle player, Paddle ai);
void update_ai(Paddle* ai, Ball ball);
void cleanup();

int main() {
    init();
    
    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle player = {0, (HEIGHT - PADDLE_HEIGHT) / 2};
    Paddle ai = {WIDTH - 1, (HEIGHT - PADDLE_HEIGHT) / 2};
    
    int ch;
    while (1) {
        draw(ball, player, ai);
        update_ball(&ball, player, ai);
        update_ai(&ai, ball);
        
        ch = getch();
        switch (ch) {
            case 'w':
                if (player.y > 0) player.y--;
                break;
            case 's':
                if (player.y < HEIGHT - PADDLE_HEIGHT) player.y++;
                break;
            case 'q':
                cleanup();
                return 0;
        }

        usleep(100000); // Control game speed
    }

    cleanup();
    return 0;
}

void init() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    nodelay(stdscr, TRUE);
    timeout(100);
}

void draw(Ball ball, Paddle player, Paddle ai) {
    clear();
    mvaddch(ball.y, ball.x, BALL_SYMBOL);
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(player.y + i, player.x, PADDLE_SYMBOL);
        mvaddch(ai.y + i, ai.x, PADDLE_SYMBOL);
    }
    refresh();
}

void update_ball(Ball* ball, Paddle player, Paddle ai) {
    static int ball_dir_x = 1, ball_dir_y = 1;

    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball_dir_y *= -1;
    }
    if (ball->x <= player.x + 1 && ball->y >= player.y && ball->y <= player.y + PADDLE_HEIGHT - 1) {
        ball_dir_x *= -1;
    }
    if (ball->x >= ai.x - 1 && ball->y >= ai.y && ball->y <= ai.y + PADDLE_HEIGHT - 1) {
        ball_dir_x *= -1;
    }
    
    ball->x += ball_dir_x;
    ball->y += ball_dir_y;

    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    }
}

void update_ai(Paddle* ai, Ball ball) {
    if (ball.y < ai->y) {
        if (ai->y > 0) ai->y--;
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1) {
        if (ai->y < HEIGHT - PADDLE_HEIGHT) ai->y++;
    }
}

void cleanup() {
    endwin();
}