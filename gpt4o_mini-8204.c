//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 1
#define PADDLE_HEIGHT 3
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'
#define DELAY 30000 // Delay for controlling game speed

typedef struct {
    int x, y; // Position of the ball
    int vel_x, vel_y; // Velocity of the ball
} Ball;

typedef struct {
    int x, y; // Position of the paddle
} Paddle;

void init_game(Ball *ball, Paddle *player, Paddle *opponent) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->vel_x = 1;
    ball->vel_y = 1;

    player->x = 1; // Player paddle position
    player->y = HEIGHT / 2 - PADDLE_HEIGHT / 2; // Center player paddle

    opponent->x = WIDTH - 2; // AI paddle position
    opponent->y = HEIGHT / 2 - PADDLE_HEIGHT / 2; // Center opponent paddle
}

void draw_boundary() {
    for (int i = 0; i < WIDTH + 2; i++)
        mvprintw(0, i, "#");
    for (int i = 1; i < HEIGHT + 1; i++) {
        mvprintw(i, 0, "#");
        mvprintw(i, WIDTH + 1, "#");
    }
    for (int i = 0; i < WIDTH + 2; i++)
        mvprintw(HEIGHT + 1, i, "#");
}

void draw_ball(Ball *ball) {
    mvprintw(ball->y + 1, ball->x + 1, "%c", BALL_SYMBOL);
}

void draw_paddle(Paddle *paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(paddle->y + i + 1, paddle->x + 1, "%c", PADDLE_SYMBOL);
    }
}

void update_ball(Ball *ball, Paddle *player, Paddle *opponent) {
    ball->x += ball->vel_x;
    ball->y += ball->vel_y;

    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->vel_y *= -1; // Reverse ball direction on Y boundary
    }

    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->vel_x *= -1; // Reverse ball direction on X boundary
    }

    // Collision with player paddle
    if (ball->x == player->x + 1 && ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT) {
        ball->vel_x *= -1;
    }

    // Collision with opponent paddle
    if (ball->x == opponent->x + 1 && ball->y >= opponent->y && ball->y < opponent->y + PADDLE_HEIGHT) {
        ball->vel_x *= -1;
    }
}

void ai_move(Ball *ball, Paddle *opponent) {
    if (ball->y < opponent->y) {
        if (opponent->y > 0) opponent->y--;
    } else if (ball->y > opponent->y + PADDLE_HEIGHT - 1) {
        if (opponent->y < HEIGHT - PADDLE_HEIGHT) opponent->y++;
    }
}

int main() {
    Ball ball;
    Paddle player, opponent;

    initscr(); // Initialize ncurses
    noecho();
    cbreak();
    nodelay(stdscr, TRUE); // Non-blocking input
    keypad(stdscr, TRUE);
    curs_set(0); // Hide cursor
    srand(time(NULL)); // Seed random number generator

    init_game(&ball, &player, &opponent);

    while (1) {
        clear(); // Clear screen
        draw_boundary();
        draw_ball(&ball);
        draw_paddle(&player);
        draw_paddle(&opponent);

        update_ball(&ball, &player, &opponent);
        ai_move(&ball, &opponent);

        int ch = getch();
        if (ch == 'q') break; // Quit if 'q' is pressed
        if (ch == 'w' && player.y > 0) player.y--; // Move player up
        if (ch == 's' && player.y < HEIGHT - PADDLE_HEIGHT) player.y++; // Move player down

        usleep(DELAY); // Control game speed
    }

    endwin(); // End ncurses mode
    return 0;
}