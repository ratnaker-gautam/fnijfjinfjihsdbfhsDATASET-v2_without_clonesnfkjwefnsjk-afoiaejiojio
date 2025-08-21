//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: unmistakable
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL 'O'
#define PADDLE '|'
#define AI_SPEED 1

typedef struct {
    int x, y;
    int dirX, dirY;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void init() {
    initscr();              // Start ncurses mode
    noecho();               // Don't echo pressed keys
    cbreak();               // Disable line buffering
    curs_set(0);           // Hide cursor
    timeout(100);          // Set getch to block for 100 ms
}

void draw_borders() {
    for (int i = 0; i <= HEIGHT; i++) {
        mvprintw(i, 0, "|");
        mvprintw(i, WIDTH, "|");
    }
    for (int j = 0; j <= WIDTH; j++) {
        mvprintw(0, j, "-");
        mvprintw(HEIGHT, j, "-");
    }
}

void draw_ball(Ball* ball) {
    mvprintw(ball->y, ball->x, "%c", BALL);
}

void draw_paddle(Paddle* paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(paddle->y + i, paddle->x, "%c", PADDLE);
    }
}

void clear_position(int x, int y) {
    mvprintw(y, x, " ");
}

void move_ball(Ball* ball, Paddle* player, Paddle* ai) {
    clear_position(ball->x, ball->y);

    ball->x += ball->dirX;
    ball->y += ball->dirY;

    // Ball collision with top/bottom wall
    if (ball->y <= 1 || ball->y >= HEIGHT - 1) {
        ball->dirY = -ball->dirY;
    }

    // Ball collision with paddles
    if (ball->x == player->x + PADDLE_WIDTH && ball->y >= player->y && ball->y <= player->y + PADDLE_HEIGHT) {
        ball->dirX = -ball->dirX;
    }
    if (ball->x == ai->x && ball->y >= ai->y && ball->y <= ai->y + PADDLE_HEIGHT) {
        ball->dirX = -ball->dirX;
    }

    if (ball->x < 1 || ball->x > WIDTH - 1) {
        ball->x = WIDTH / 2; // Reset ball
        ball->y = HEIGHT / 2;
        ball->dirX = 1;      // Start moving right
        ball->dirY = 1;      // Move downwards
    }
}

void move_ai(Paddle* ai, Ball* ball) {
    if (ai->y < ball->y && ai->y + PADDLE_HEIGHT < HEIGHT) {
        ai->y++;
    } else if (ai->y > ball->y) {
        ai->y--;
    }
}

int main() {
    init();

    Paddle player = {WIDTH - 1, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {0, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};

    int ch;
    while (1) {
        clear();          // Clear the screen
        draw_borders();   // Draw borders
        draw_ball(&ball); // Draw ball
        draw_paddle(&player); // Draw player paddle
        draw_paddle(&ai); // Draw AI paddle 

        // AI Movement
        move_ai(&ai, &ball);

        // Player movement
        ch = getch();
        if (ch == 'w' && player.y > 1) {
            player.y--;
        }
        if (ch == 's' && player.y + PADDLE_HEIGHT < HEIGHT) {
            player.y++;
        }

        move_ball(&ball, &player, &ai); // Move the ball
        refresh(); // Refresh screen to show drawings
        usleep(100000); // Sleep for a while to slow down the game
    }

    endwin(); // End ncurses mode
    return 0;
}