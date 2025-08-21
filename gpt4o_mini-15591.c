//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_SIZE 3
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '#'

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void initialize();
void cleanup();
void draw(int ballX, int ballY, int playerX, int playerY, int aiY);
void update_ball(Ball *ball, Paddle *player, Paddle *ai);
void update_ai(Ball *ball, Paddle *ai);
int check_collision(Ball *ball, Paddle *paddle);

int main() {
    initialize();

    Paddle player = {1, HEIGHT / 2 - PADDLE_SIZE / 2};
    Paddle ai = {WIDTH - 2, HEIGHT / 2 - PADDLE_SIZE / 2};
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};

    while (1) {
        clear();
        draw(ball.x, ball.y, player.x, player.y, ai.y);

        if (getch() == 'q') break;  // Quit the game
        
        // Move paddle according to user input
        int ch = getch();
        if (ch == 'w' && player.y > 0) player.y--;
        if (ch == 's' && player.y < HEIGHT - PADDLE_SIZE) player.y++;

        update_ai(&ball, &ai);
        update_ball(&ball, &player, &ai);
        
        usleep(50000);  // Control the game speed
    }

    cleanup();
    return 0;
}

void initialize() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    timeout(100);
}

void cleanup() {
    endwin();
}

void draw(int ballX, int ballY, int playerX, int playerY, int aiY) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == ballX && y == ballY) {
                printw("%c", BALL_SYMBOL);
            } else if (x == playerX && y >= playerY && y < playerY + PADDLE_SIZE) {
                printw("%c", PADDLE_SYMBOL);
            } else if (x == WIDTH - 2 && y >= aiY && y < aiY + PADDLE_SIZE) {
                printw("%c", PADDLE_SYMBOL);
            } else {
                printw(" ");
            }
        }
        printw("\n");
    }
    refresh();
}

void update_ball(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    // Check for top and bottom wall collision
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dy = -ball->dy;  // Bounce off the wall
    }
    
    // Check for paddle collisions
    if (check_collision(ball, player) || check_collision(ball, ai)) {
        ball->dx = -ball->dx;  // Reverse direction
    }
    
    // Reset ball if it goes out of bounds
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->dx = 1; // reset direction towards player
        ball->dy = 1; // default downward direction
    }
}

void update_ai(Ball *ball, Paddle *ai) {
    if (ball->y < ai->y) {
        if (ai->y > 0) ai->y--;  // Move up
    } else if (ball->y > ai->y + PADDLE_SIZE - 1) {
        if (ai->y < HEIGHT - PADDLE_SIZE) ai->y++;  // Move down
    }
}

int check_collision(Ball *ball, Paddle *paddle) {
    return (ball->x == paddle->x && ball->y >= paddle->y && ball->y < paddle->y + PADDLE_SIZE);
}