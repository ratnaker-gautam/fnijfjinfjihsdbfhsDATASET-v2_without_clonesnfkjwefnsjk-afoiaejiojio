//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_SIZE 4
#define BALL_SPEED 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int y;
} Paddle;

void init();
void draw(Ball *ball, Paddle *player, Paddle *ai);
void update(Ball *ball, Paddle *player, Paddle *ai);
void move_ai(Paddle *ai, Ball *ball);
int collision(Ball *ball, Paddle *paddle);
void cleanup();

int main() {
    Ball ball;
    Paddle player, ai;
    
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    
    player.y = HEIGHT / 2 - PADDLE_SIZE / 2;
    ai.y = HEIGHT / 2 - PADDLE_SIZE / 2;

    int ball_dx = BALL_SPEED, ball_dy = BALL_SPEED;

    init();

    while (1) {
        clear();

        draw(&ball, &player, &ai);
        
        int ch = getch();
        switch (ch) {
            case 'w': if (player.y > 0) player.y--; break; // Move up
            case 's': if (player.y < HEIGHT - PADDLE_SIZE) player.y++; break; // Move down
            case 'q': cleanup(); exit(0); // Quit
        }
        
        ball.x += ball_dx;
        ball.y += ball_dy;

        if (collision(&ball, &player)) ball_dx = BALL_SPEED;  
        if (collision(&ball, &ai)) ball_dx = -BALL_SPEED;

        if (ball.y <= 0 || ball.y >= HEIGHT - 1) ball_dy = -ball_dy; // Bounce off top and bottom

        move_ai(&ai, &ball);

        usleep(100000); // Control the speed of the game
    }

    cleanup();
    return 0;
}

void init() {
    initscr();
    noecho();
    cbreak();
    timeout(0);
    curs_set(0);
    keypad(stdscr, TRUE);
}

void draw(Ball *ball, Paddle *player, Paddle *ai) {
    // Draw paddles
    for (int i = 0; i < PADDLE_SIZE; i++) {
        mvprintw(player->y + i, 1, "#");
        mvprintw(ai->y + i, WIDTH - 2, "#");
    }

    // Draw ball
    mvprintw(ball->y, ball->x, "O");

    // Refresh the screen
    refresh();
}

void move_ai(Paddle *ai, Ball *ball) {
    if (ball->y < ai->y && ai->y > 0) {
        ai->y--; // Move up
    } else if (ball->y > ai->y + PADDLE_SIZE - 1 && ai->y < HEIGHT - PADDLE_SIZE) {
        ai->y++; // Move down
    }
}

int collision(Ball *ball, Paddle *paddle) {
    return ball->x <= 2 && ball->y >= paddle->y && ball->y <= paddle->y + PADDLE_SIZE - 1;
}

void cleanup() {
    endwin();
}