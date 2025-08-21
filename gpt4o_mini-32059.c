//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SPEED 10000

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int direction; // 1 for down, -1 for up
} Paddle;

typedef struct {
    Position position;
    Position velocity;
} Ball;

void initialize_game(Paddle *player, Paddle *ai, Ball *ball) {
    player->position.x = 1;
    player->position.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    player->direction = 0;

    ai->position.x = WIDTH - 2;
    ai->position.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai->direction = 0;

    ball->position.x = WIDTH / 2;
    ball->position.y = HEIGHT / 2;
    ball->velocity.x = 1;
    ball->velocity.y = 1;
}

void draw_paddle(Paddle *paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(paddle->position.y + i, paddle->position.x, "|");
    }
}

void draw_ball(Ball *ball) {
    mvprintw(ball->position.y, ball->position.x, "O");
}

void move_paddle(Paddle *paddle) {
    if (paddle->direction == 1 && paddle->position.y + PADDLE_HEIGHT < HEIGHT)
        paddle->position.y++;
    else if (paddle->direction == -1 && paddle->position.y > 0)
        paddle->position.y--;
}

void update_ai(Paddle *ai, Ball *ball) {
    if (ball->position.y > ai->position.y + PADDLE_HEIGHT) {
        ai->direction = 1;
    } 
    else if (ball->position.y < ai->position.y) {
        ai->direction = -1;
    } 
    else {
        ai->direction = 0;
    }
    move_paddle(ai);
}

void update_ball(Ball *ball, Paddle *player, Paddle *ai) {
    ball->position.x += ball->velocity.x;
    ball->position.y += ball->velocity.y;

    // Check for top and bottom wall collisions
    if (ball->position.y <= 0 || ball->position.y >= HEIGHT - 1) {
        ball->velocity.y = -ball->velocity.y;
    }

    // Check for paddle collisions
    if (ball->position.x == player->position.x + 1 && ball->position.y >= player->position.y && ball->position.y < player->position.y + PADDLE_HEIGHT) {
        ball->velocity.x = -ball->velocity.x;
    } 
    else if (ball->position.x == ai->position.x - 1 && ball->position.y >= ai->position.y && ball->position.y < ai->position.y + PADDLE_HEIGHT) {
        ball->velocity.x = -ball->velocity.x;
    }

    // Reset ball if it goes out of bounds
    if (ball->position.x <= 0 || ball->position.x >= WIDTH) {
        ball->position.x = WIDTH / 2;
        ball->position.y = HEIGHT / 2;
        ball->velocity.x = 1;
        ball->velocity.y = 1;
    }
}

void handle_input(Paddle *player) {
    int ch = getch();
    if (ch == 'w') {
        player->direction = -1; // Move up
    } 
    else if (ch == 's') {
        player->direction = 1; // Move down
    } 
    else {
        player->direction = 0; // Stop
    }
}

int main() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    timeout(0); // Non-blocking getch
    curs_set(0); // Hide cursor

    Paddle player, ai;
    Ball ball;
    initialize_game(&player, &ai, &ball);

    while (1) {
        clear();
        draw_paddle(&player);
        draw_paddle(&ai);
        draw_ball(&ball);
        refresh();

        handle_input(&player);
        move_paddle(&player);
        update_ai(&ai, &ball);
        update_ball(&ball, &player, &ai);
        usleep(BALL_SPEED);
    }

    endwin();
    return 0;
}