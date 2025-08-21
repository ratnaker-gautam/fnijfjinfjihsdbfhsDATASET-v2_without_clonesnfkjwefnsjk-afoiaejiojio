//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: high level of detail
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define PADDLE_MARGIN 2
#define BALL_SIZE 1
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 24

typedef struct {
    int x;
    int y;
    int dy;
} Ball;

typedef struct {
    int x;
    int y;
} Paddle;

void init();
void draw_borders();
void draw_paddle(Paddle paddle);
void draw_ball(Ball ball);
void move_ball(Ball *ball, Paddle player, Paddle ai);
void update_ai(Paddle *ai, Ball ball);
void cleanup();

int main() {
    init();

    Paddle player = {PADDLE_MARGIN, (SCREEN_HEIGHT / 2) - (PADDLE_HEIGHT / 2)};
    Paddle ai = {SCREEN_WIDTH - PADDLE_MARGIN - PADDLE_WIDTH, (SCREEN_HEIGHT / 2) - (PADDLE_HEIGHT / 2)};
    Ball ball = {SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, 1};

    int ch;
    while ((ch = getch()) != 'q') { // Press 'q' to quit
        if (ch == KEY_UP && player.y > 0) {
            player.y--;
        } else if (ch == KEY_DOWN && player.y < SCREEN_HEIGHT - PADDLE_HEIGHT) {
            player.y++;
        }

        update_ai(&ai, ball);
        move_ball(&ball, player, ai);
        
        clear();
        draw_borders();
        draw_paddle(player);
        draw_paddle(ai);
        draw_ball(ball);
        refresh();
        usleep(50000); // Control the speed of the game
    }

    cleanup();
    return 0;
}

void init() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);
}

void draw_borders() {
    for (int x = 0; x < SCREEN_WIDTH; x++) {
        mvaddch(0, x, '#');
        mvaddch(SCREEN_HEIGHT - 1, x, '#');
    }
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        mvaddch(y, 0, '#');
        mvaddch(y, SCREEN_WIDTH - 1, '#');
    }
}

void draw_paddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(paddle.y + i, paddle.x, '|');
    }
}

void draw_ball(Ball ball) {
    mvaddch(ball.y, ball.x, 'O');
}

void move_ball(Ball *ball, Paddle player, Paddle ai) {
    // Update ball's position
    ball->x += ball->dy;

    // Ball collision with paddles
    if (ball->x == player.x + PADDLE_WIDTH && ball->y >= player.y && ball->y < player.y + PADDLE_HEIGHT) {
        ball->dy = -ball->dy;
    } else if (ball->x == ai.x - BALL_SIZE && ball->y >= ai.y && ball->y < ai.y + PADDLE_HEIGHT) {
        ball->dy = -ball->dy;
    }

    // Ball collision with top and bottom
    if (ball->y <= 1 || ball->y >= SCREEN_HEIGHT - 2) {
        ball->dy = -ball->dy;
    }

    // Reset ball if it goes out of bounds
    if (ball->x <= 1 || ball->x >= SCREEN_WIDTH - 2) {
        ball->x = SCREEN_WIDTH / 2;
        ball->y = SCREEN_HEIGHT / 2;
    }
}

void update_ai(Paddle *ai, Ball ball) {
    // Simple AI: moves towards the ball's y position
    if (ball.y < ai->y && ai->y > 1) {
        ai->y--;
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1 && ai->y < SCREEN_HEIGHT - PADDLE_HEIGHT - 1) {
        ai->y++;
    }
}

void cleanup() {
    endwin();
}