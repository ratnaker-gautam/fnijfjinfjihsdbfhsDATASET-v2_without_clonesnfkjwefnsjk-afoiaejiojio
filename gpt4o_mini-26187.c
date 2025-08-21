//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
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

void init() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    timeout(0);
    curs_set(0);
    clear();
}

void draw_border() {
    for (int i = 0; i < WIDTH; i++) {
        mvaddch(0, i, '-');
        mvaddch(HEIGHT - 1, i, '-');
    }
    for (int i = 0; i < HEIGHT; i++) {
        mvaddch(i, 0, '|');
        mvaddch(i, WIDTH - 1, '|');
    }
}

void draw_ball(Ball ball) {
    mvaddch(ball.y, ball.x, 'O');
}

void draw_paddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(paddle.y + i, paddle.x, '|');
    }
}

void move_paddle(Paddle *paddle, int direction) {
    if (direction == 'w' && paddle->y > 1) {
        paddle->y--;
    } else if (direction == 's' && paddle->y < HEIGHT - PADDLE_HEIGHT - 1) {
        paddle->y++;
    }
}

void update_ball(Ball *ball, Paddle player, Paddle ai) {
    ball->x += BALL_SPEED;
    
    // Collide with top and bottom walls
    if (ball->y <= 1 || ball->y >= HEIGHT - 2) {
        ball->y = (ball->y <= 1) ? 1 : HEIGHT - 2;
    }

    // Check for paddle collisions
    if (ball->x <= 1 && ball->y >= player.y && ball->y < player.y + PADDLE_HEIGHT) {
        ball->x = 1; // Reflect off player's paddle
    } 
    if (ball->x >= WIDTH - 2 && ball->y >= ai.y && ball->y < ai.y + PADDLE_HEIGHT) {
        ball->x = WIDTH - 2; // Reflect off AI paddle
    }

    // Reset ball if out of bounds
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->x = WIDTH / 2; // Reset to center
        ball->y = HEIGHT / 2;
    }
}

void ai_move(Paddle *ai, Ball ball) {
    if (ball.y < ai->y) {
        if (ai->y > 1)
            ai->y--;
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1) {
        if (ai->y < HEIGHT - PADDLE_HEIGHT - 1)
            ai->y++;
    }
}

int main() {
    init();

    Paddle player = {1, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {WIDTH - 2, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Ball ball = {WIDTH / 2, HEIGHT / 2};

    while (1) {
        clear();
        draw_border();
        draw_paddle(player);
        draw_paddle(ai);
        draw_ball(ball);

        // Check for user input
        int input = getch();
        if (input == 'q') break;  // Quit game
        move_paddle(&player, input);

        // Update ball position
        update_ball(&ball, player, ai);
        
        // Move AI
        ai_move(&ai, ball);

        // Refresh the screen and control game speed
        refresh();
        usleep(100000);
    }

    endwin();
    return 0;
}