//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_SIZE 4
#define BALL_SIZE 1

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void init();
void draw(Ball *ball, Paddle *player, Paddle *ai);
void input(Paddle *player);
void update(Ball *ball, Paddle *player, Paddle *ai);
int check_collision(Ball *ball, Paddle *paddle);
void reposition_ball(Ball *ball);

int main() {
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};
    Paddle player = {2, HEIGHT / 2 - PADDLE_SIZE / 2};
    Paddle ai = {WIDTH - 3, HEIGHT / 2 - PADDLE_SIZE / 2};

    init();
    
    while (1) {
        draw(&ball, &player, &ai);
        input(&player);
        update(&ball, &player, &ai);
        usleep(100000);  // Sleep for a short duration
    }

    endwin();  // Close ncurses
    return 0;
}

void init() {
    initscr();            // Start ncurses mode
    noecho();            // Do not print input
    cbreak();            // Disable line buffering
    keypad(stdscr, TRUE); // Enable special keys
    curs_set(0);         // Hide cursor
    nodelay(stdscr, TRUE); // Make getch non-blocking
}

void draw(Ball *ball, Paddle *player, Paddle *ai) {
    clear(); // Clear the screen
    mvprintw(ball->y, ball->x, "O"); // Draw the ball
    for (int i = 0; i < PADDLE_SIZE; i++) {
        mvprintw(player->y + i, player->x, "|"); // Draw player's paddle
        mvprintw(ai->y + i, ai->x, "|"); // Draw AI's paddle
    }
    refresh(); // Refresh to show the changes
}

void input(Paddle *player) {
    int ch = getch();
    switch (ch) {
        case 'w':
            if (player->y > 0) player->y--; // Move up
            break;
        case 's':
            if (player->y + PADDLE_SIZE < HEIGHT) player->y++; // Move down
            break;
        case 'q':
            endwin();
            exit(0); // Exit on 'q'
    }
}

void update(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    // Check for ball collision with top and bottom walls
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dy *= -1; // Reverse direction
    }

    // Check collision with paddles
    if (check_collision(ball, player) || check_collision(ball, ai)) {
        ball->dx *= -1; // Reverse direction
    }

    // AI Movement
    if (ball->y < ai->y) {
        if (ai->y > 0) ai->y--; // Move AI paddle up
    } else if (ball->y > ai->y + PADDLE_SIZE - 1) {
        if (ai->y + PADDLE_SIZE < HEIGHT) ai->y++; // Move AI paddle down
    }

    // Reposition ball if it goes out of bounds
    if (ball->x < 0 || ball->x > WIDTH) {
        reposition_ball(ball); // Reset ball position
    }
}

int check_collision(Ball *ball, Paddle *paddle) {
    return (ball->x == paddle->x && ball->y >= paddle->y && ball->y < paddle->y + PADDLE_SIZE);
}

void reposition_ball(Ball *ball) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dx = (rand() % 2 == 0) ? 1 : -1; // Randomize direction
    ball->dy = (rand() % 2 == 0) ? 1 : -1;
}