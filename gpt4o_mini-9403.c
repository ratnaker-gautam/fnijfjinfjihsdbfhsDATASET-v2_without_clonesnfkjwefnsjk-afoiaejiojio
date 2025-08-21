//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 50
#define HEIGHT 20
#define PADDLE_HEIGHT 3
#define PADDLE_WIDTH 1
#define BALL 'O'
#define PADDLE '|'

// Structure to store the ball properties
typedef struct {
    int x, y;
    int dir_x, dir_y;
} Ball;

// Structure to store the paddle properties
typedef struct {
    int x, y;
} Paddle;

// Function prototypes
void init();
void draw(Ball *ball, Paddle *player, Paddle *ai);
void update(Ball *ball, Paddle *player, Paddle *ai);
void move_ball(Ball *ball, Paddle *player, Paddle *ai);
void move_ai(Paddle *ai, Ball *ball);
int check_collision(Ball *ball, Paddle *paddle);

int main() {
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};
    Paddle player = {1, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {WIDTH - 2, HEIGHT / 2 - PADDLE_HEIGHT / 2};

    init();

    while (1) {
        clear();
        draw(&ball, &player, &ai);
        update(&ball, &player, &ai);
        move_ball(&ball, &player, &ai);
        move_ai(&ai, &ball);
        refresh();
        usleep(100000); // Control the game speed
    }

    endwin();
    return 0;
}

void init() {
    initscr(); // Initialize window
    cbreak(); // Disable line buffering
    noecho(); // Don't echo keypresses
    nodelay(stdscr, TRUE); // Don't block on getch()
}

void draw(Ball *ball, Paddle *player, Paddle *ai) {
    mvaddch(ball->y, ball->x, BALL);
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(player->y + i, player->x, PADDLE);
        mvaddch(ai->y + i, ai->x, PADDLE);
    }

    mvprintw(0, 0, "Use W/S to move your paddle (up/down). Press Q to quit.");
}

void update(Ball *ball, Paddle *player, Paddle *ai) {
    int ch = getch();
    if (ch == 'w' && player->y > 0) {
        player->y--;
    }
    if (ch == 's' && player->y < HEIGHT - PADDLE_HEIGHT) {
        player->y++;
    }
    if (ch == 'q') {
        endwin();
        exit(0);
    }
}

void move_ball(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x += ball->dir_x;
    ball->y += ball->dir_y;

    // Ball bouncing off top and bottom walls
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dir_y *= -1;
    }

    // Ball collision with paddles
    if (check_collision(ball, player) || check_collision(ball, ai)) {
        ball->dir_x *= -1;
    }

    // Reset ball if it goes out of bounds
    if (ball->x < 0 || ball->x >= WIDTH) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    }
}

void move_ai(Paddle *ai, Ball *ball) {
    if (ball->y < ai->y) {
        ai->y = ai->y > 0 ? ai->y - 1 : 0;
    } else if (ball->y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y = ai->y < HEIGHT - PADDLE_HEIGHT ? ai->y + 1 : HEIGHT - PADDLE_HEIGHT;
    }
}

int check_collision(Ball *ball, Paddle *paddle) {
    return ball->x == paddle->x &&
           ball->y >= paddle->y &&
           ball->y < paddle->y + PADDLE_HEIGHT;
}