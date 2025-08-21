//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: paranoid
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

#define PADDLE_WIDTH 1
#define PADDLE_HEIGHT 4
#define BALL_WIDTH 1
#define WIN_WIDTH 80
#define WIN_HEIGHT 24
#define AI_REACTION_TIME 50

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y, dirX, dirY;
} Ball;

void init();
void draw(Paddle *player, Paddle *ai, Ball *ball);
void update(Paddle *player, Paddle *ai, Ball *ball);
void move_ai(Paddle *ai, Ball *ball);
int collision(Paddle *paddle, Ball *ball);
void cleanup();

int main() {
    init();

    Paddle player = {1, WIN_HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {WIN_WIDTH - 2, WIN_HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Ball ball = {WIN_WIDTH / 2, WIN_HEIGHT / 2, 1, 1};

    while (1) {
        draw(&player, &ai, &ball);
        update(&player, &ai, &ball);
        move_ai(&ai, &ball);
        usleep(10000); // Control game speed
    }

    cleanup();
    return 0;
}

void init() {
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    srand(time(NULL));
}

void draw(Paddle *player, Paddle *ai, Ball *ball) {
    clear();
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(player->y + i, player->x, "|");
        mvprintw(ai->y + i, ai->x, "|");
    }
    mvprintw(ball->y, ball->x, "O");
    refresh();
}

void update(Paddle *player, Paddle *ai, Ball *ball) {
    int ch = getch();
    if (ch == 'w' && player->y > 0) {
        player->y--;
    } else if (ch == 's' && player->y < WIN_HEIGHT - PADDLE_HEIGHT) {
        player->y++;
    }

    ball->x += ball->dirX;
    ball->y += ball->dirY;

    if (ball->y >= WIN_HEIGHT - 1 || ball->y <= 0) {
        ball->dirY = -ball->dirY; // Bounce off top/bottom
    }

    if (collision(player, ball) || collision(ai, ball)) {
        ball->dirX = -ball->dirX; // Reverse X direction on collision
    }

    if (ball->x < 0 || ball->x >= WIN_WIDTH) {
        ball->x = WIN_WIDTH / 2; // Reset ball position
        ball->y = WIN_HEIGHT / 2;
        ball->dirX = (rand() % 2 == 0) ? 1 : -1; // Randomly change direction
        ball->dirY = (rand() % 2 == 0) ? 1 : -1;
    }
}

void move_ai(Paddle *ai, Ball *ball) {
    if (ball->x > WIN_WIDTH / 2) {
        // AI controlled paddle only moves when the ball is nearer to AI's side
        if (ai->y < ball->y && ai->y < WIN_HEIGHT - PADDLE_HEIGHT) {
            ai->y++;
        } else if (ai->y > ball->y && ai->y > 0) {
            ai->y--;
        }
    }
    usleep(AI_REACTION_TIME); // Simulate AI reaction time
}

int collision(Paddle *paddle, Ball *ball) {
    return (ball->x == paddle->x &&
            ball->y >= paddle->y &&
            ball->y <= paddle->y + PADDLE_HEIGHT - 1);
}

void cleanup() {
    endwin();
}