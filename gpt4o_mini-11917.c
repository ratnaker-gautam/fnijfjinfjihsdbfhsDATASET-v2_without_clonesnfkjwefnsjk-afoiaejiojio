//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: artistic
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SPEED 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void draw_border();
void move_ball(Ball *ball, Paddle *player, Paddle *ai);
void ai_move(Paddle *ai, Ball *ball);
void draw_game(Ball ball, Paddle player, Paddle ai);

int main() {
    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle player = {1, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {WIDTH - 2, HEIGHT / 2 - PADDLE_HEIGHT / 2};

    int dx = BALL_SPEED, dy = BALL_SPEED;

    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    
    // Start with the border drawn
    draw_border();

    while (1) {
        clear();
        draw_border();
        ai_move(&ai, &ball);
        
        move_ball(&ball, &player, &ai);
        draw_game(ball, player, ai);
        
        refresh();
        usleep(10000);

        int ch = getch();
        if (ch == 'q') break;

        if (ch == KEY_UP && player.y > 1) player.y--;
        else if (ch == KEY_DOWN && player.y < HEIGHT - PADDLE_HEIGHT) player.y++;
    }
    
    endwin();
    return 0;
}

void draw_border() {
    for (int i = 0; i < WIDTH; i++) {
        mvaddch(0, i, '-');
        mvaddch(HEIGHT, i, '-');
    }
    for (int i = 1; i < HEIGHT; i++) {
        mvaddch(i, 0, '|');
        mvaddch(i, WIDTH - 1, '|');
    }
}

void move_ball(Ball *ball, Paddle *player, Paddle *ai) {
    static int dx = BALL_SPEED;
    static int dy = BALL_SPEED;

    ball->x += dx;
    ball->y += dy;

    if (ball->y <= 1 || ball->y >= HEIGHT - 1) dy *= -1;

    // Player Paddle Collision
    if (ball->x == player->x + 1 && ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT) {
        dx *= -1;
        ball->x = player->x + 1; // reposition ball
    }

    // AI Paddle Collision
    if (ball->x == ai->x - 1 && ball->y >= ai->y && ball->y < ai->y + PADDLE_HEIGHT) {
        dx *= -1;
        ball->x = ai->x - 1; // reposition ball
    }

    // Reset ball if it goes out of bounds
    if (ball->x < 1 || ball->x >= WIDTH - 1) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        dx *= -1; // Change direction
    }
}

void ai_move(Paddle *ai, Ball *ball) {
    if (ball->y < ai->y) {
        if (ai->y > 1) ai->y--;
    } else if (ball->y > ai->y + PADDLE_HEIGHT - 1) {
        if (ai->y < HEIGHT - PADDLE_HEIGHT) ai->y++;
    }
}

void draw_game(Ball ball, Paddle player, Paddle ai) {
    mvaddch(ball.y, ball.x, 'O');
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(player.y + i, player.x, '#');
        mvaddch(ai.y + i, ai.x, '#');
    }
}