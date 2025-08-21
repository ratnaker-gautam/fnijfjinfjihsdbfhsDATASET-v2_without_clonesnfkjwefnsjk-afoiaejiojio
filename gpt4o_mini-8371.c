//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: multivariable
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 5
#define BALL_CHAR 'O'
#define PADDLE_CHAR '#'

typedef struct {
    int x, y;
    int velocityX, velocityY;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void initialize();
void draw(Ball ball, Paddle player, Paddle ai);
void update(Ball* ball, Paddle* player, Paddle* ai);
void move_ai(Paddle* ai, Ball ball);
int collision(Paddle paddle, Ball ball);

int main() {
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};
    Paddle player = {1, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {WIDTH - 2, HEIGHT / 2 - PADDLE_HEIGHT / 2};

    initialize();

    while (1) {
        // Input handling
        int ch = getch();
        switch (ch) {
            case 'w': if (player.y > 0) player.y--; break;
            case 's': if (player.y < HEIGHT - PADDLE_HEIGHT) player.y++; break;
            case 'q': endwin(); exit(0); break;
        }

        // Update game state
        update(&ball, &player, &ai);
        move_ai(&ai, ball);
        
        // Draw the game
        draw(ball, player, ai);
        
        // Frame rate
        usleep(100000);
    }

    endwin();
    return 0;
}

void initialize() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    timeout(0);
}

void draw(Ball ball, Paddle player, Paddle ai) {
    clear();

    // Draw ball
    mvaddch(ball.y, ball.x, BALL_CHAR);

    // Draw player paddle
    for (int i = 0; i < PADDLE_HEIGHT; i++)
        mvaddch(player.y + i, player.x, PADDLE_CHAR);

    // Draw AI paddle
    for (int i = 0; i < PADDLE_HEIGHT; i++)
        mvaddch(ai.y + i, ai.x, PADDLE_CHAR);

    refresh();
}

void update(Ball* ball, Paddle* player, Paddle* ai) {
    ball->x += ball->velocityX;
    ball->y += ball->velocityY;

    // Ball collision with top and bottom walls
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->velocityY *= -1;
    }

    // Ball collision with paddles
    if (collision(*player, *ball) || collision(*ai, *ball)) {
        ball->velocityX *= -1;
    }

    // Reset ball if it goes out of bounds
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->velocityX = (ball->velocityX > 0) ? 1 : -1;
    }
}

void move_ai(Paddle* ai, Ball ball) {
    if (ball.y < ai->y) {
        if (ai->y > 0) ai->y--;
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1) {
        if (ai->y < HEIGHT - PADDLE_HEIGHT) ai->y++;
    }
}

int collision(Paddle paddle, Ball ball) {
    return (ball.x == paddle.x) && (ball.y >= paddle.y && ball.y < paddle.y + PADDLE_HEIGHT);
}