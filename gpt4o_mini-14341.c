//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: unmistakable
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'
#define AI_SPEED 1
#define BALL_SPEED 1

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void init_game(Ball *ball, Paddle *player, Paddle *ai);
void draw(Ball *ball, Paddle *player, Paddle *ai);
void update_ball(Ball *ball, Paddle *player, Paddle *ai);
void move_ai(Paddle *ai, Ball *ball);
void check_collision(Ball *ball, Paddle *player, Paddle *ai);
void move_paddle(Paddle *paddle, int direction);

int main() {
    Ball ball;
    Paddle player, ai;

    initscr();
    noecho();
    curs_set(FALSE);
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    box(stdscr, 0, 0);
    
    init_game(&ball, &player, &ai);

    while (1) {
        clear();
        draw(&ball, &player, &ai);
        update_ball(&ball, &player, &ai);
        refresh();
        usleep(10000); // Control frame rate

        // Get user input
        int ch = getch();
        if (ch == 'q') break; // Quit on 'q'
        if (ch == KEY_UP) move_paddle(&player, -1);
        if (ch == KEY_DOWN) move_paddle(&player, 1);

        move_ai(&ai, &ball);
    }

    endwin();
    return 0;
}

void init_game(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dx = BALL_SPEED;
    ball->dy = BALL_SPEED;

    player->x = 2; // Player paddle position
    player->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    ai->x = WIDTH - 3; // AI paddle position
    ai->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw(Ball *ball, Paddle *player, Paddle *ai) {
    mvaddch(ball->y, ball->x, BALL_CHAR);
    
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(player->y + i, player->x, PADDLE_CHAR);
        mvaddch(ai->y + i, ai->x, PADDLE_CHAR);
    }
}

void update_ball(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    // Bounce off top and bottom edges
    if (ball->y <= 1 || ball->y >= HEIGHT - 1) {
        ball->dy *= -1;
    }

    check_collision(ball, player, ai);
}

void move_ai(Paddle *ai, Ball *ball) {
    if (ball->y < ai->y) {
        ai->y -= AI_SPEED;
        if (ai->y < 1) ai->y = 1;
    } else if (ball->y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y += AI_SPEED;
        if (ai->y > HEIGHT - PADDLE_HEIGHT - 1) ai->y = HEIGHT - PADDLE_HEIGHT - 1;
    }
}

void check_collision(Ball *ball, Paddle *player, Paddle *ai) {
    if ((ball->x == player->x + 1) && (ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT)) {
        ball->dx *= -1; // Bounce back
    } else if ((ball->x == ai->x - 1) && (ball->y >= ai->y && ball->y < ai->y + PADDLE_HEIGHT)) {
        ball->dx *= -1; // Bounce back
    } else if (ball->x <= 0 || ball->x >= WIDTH) {
        // Reset ball position
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    }
}

void move_paddle(Paddle *paddle, int direction) {
    paddle->y += direction;
    if (paddle->y < 1) paddle->y = 1;
    if (paddle->y > HEIGHT - PADDLE_HEIGHT - 1) paddle->y = HEIGHT - PADDLE_HEIGHT - 1;
}