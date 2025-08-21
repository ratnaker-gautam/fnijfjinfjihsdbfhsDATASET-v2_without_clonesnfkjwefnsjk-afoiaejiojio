//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: immersive
#include <ncurses.h>
#include <unistd.h>

#define PADDLE_WIDTH 1
#define PADDLE_HEIGHT 4
#define BALL_SIZE 1
#define WIDTH 40
#define HEIGHT 20

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int dirX, dirY;
} Ball;

void init();
void draw(Paddle player, Paddle ai, Ball ball);
void update(Ball *ball, Paddle *player, Paddle *ai);
void move_ai(Paddle *ai, Ball ball);

int main() {
    init();
    
    Paddle player = {2, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {WIDTH - 3, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};

    while (1) {
        clear();
        draw(player, ai, ball);
        update(&ball, &player, &ai);
        if (ball.x <= 0 || ball.x >= WIDTH - 1) {
            ball.x = WIDTH / 2;
            ball.y = HEIGHT / 2;
            ball.dirX *= -1; // Reset ball direction
        }
        usleep(50000); // Sleep for 50 milliseconds
    }

    endwin();
    return 0;
}

void init() {
    initscr();
    noecho();
    cbreak();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    curs_set(0);
}

void draw(Paddle player, Paddle ai, Ball ball) {
    mvprintw(player.y, player.x, "|");
    mvprintw(player.y + 1, player.x, "|");
    mvprintw(player.y + 2, player.x, "|");
    mvprintw(player.y + 3, player.x, "|");

    mvprintw(ai.y, ai.x, "|");
    mvprintw(ai.y + 1, ai.x, "|");
    mvprintw(ai.y + 2, ai.x, "|");
    mvprintw(ai.y + 3, ai.x, "|");

    mvprintw(ball.y, ball.x, "O");
    
    refresh();
}

void update(Ball *ball, Paddle *player, Paddle *ai) {
    int ch = getch();
    switch(ch) {
        case 'w':
            if (player->y > 0) player->y--;
            break;
        case 's':
            if (player->y < HEIGHT - PADDLE_HEIGHT) player->y++;
            break;
    }

    ball->x += ball->dirX;
    ball->y += ball->dirY;

    // Ball collision with top and bottom
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dirY *= -1;
    }
    
    // Ball collision with paddles
    if ((ball->x == player->x + PADDLE_WIDTH && ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT) || 
        (ball->x == ai->x && ball->y >= ai->y && ball->y < ai->y + PADDLE_HEIGHT)) {
        ball->dirX *= -1;
    }

    move_ai(ai, *ball);
}

void move_ai(Paddle *ai, Ball ball) {
    if (ball.y < ai->y) {
        if (ai->y > 0) ai->y--;
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1) {
        if (ai->y < HEIGHT - PADDLE_HEIGHT) ai->y++;
    }
}