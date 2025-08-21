//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: romantic
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 5
#define BALL_SYMBOL '●'
#define PADDLE_SYMBOL '█'
#define PLAYER_SYMBOL '♦'
#define AI_SYMBOL '♡'

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y[PADDLE_HEIGHT];
} Paddle;

void drawBorders();
void drawPaddle(Paddle paddle);
void drawBall(Ball ball);
void moveBall(Ball *ball, Paddle player, Paddle ai);
void moveAiPaddle(Paddle *ai, Ball ball);
void getInput(Paddle *player);

int main() {
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);
    srand(time(NULL));

    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle player = {1, {HEIGHT / 2 - 2, HEIGHT / 2 - 1, HEIGHT / 2, HEIGHT / 2 + 1, HEIGHT / 2 + 2}};
    Paddle ai = {WIDTH - 2, {0, 0, 0, 0, 0}};
    int exitGame = 0;

    mvprintw(0, (WIDTH / 2) - 7, "A Dance with Pixels");
    
    while (!exitGame) {
        clear();
        drawBorders();
        drawPaddle(player);
        drawBall(ball);
        moveAiPaddle(&ai, ball);
        drawPaddle(ai);
        
        getInput(&player);
        moveBall(&ball, player, ai);
        
        refresh();
        napms(60);
    }

    endwin();
    return 0;
}

void drawBorders() {
    for (int i = 0; i < WIDTH; i++) {
        mvaddch(0, i, '-');
        mvaddch(HEIGHT, i, '-');
    }
    for (int i = 1; i <= HEIGHT; i++) {
        mvaddch(i, 0, '|');
        mvaddch(i, WIDTH - 1, '|');
    }
}

void drawPaddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(paddle.y[i], paddle.x, (paddle.x == 1) ? PLAYER_SYMBOL : AI_SYMBOL);
    }
}

void drawBall(Ball ball) {
    mvaddch(ball.y, ball.x, BALL_SYMBOL);
}

void moveBall(Ball *ball, Paddle player, Paddle ai) {
    static int ballDirX = 1; // Right
    static int ballDirY = 1; // Down

    // Update ball position
    ball->x += ballDirX;
    ball->y += ballDirY;

    // Collision with top and bottom walls
    if (ball->y > HEIGHT - 1 || ball->y < 1) {
        ballDirY *= -1; // Reverse direction
    }

    // Paddle collision detection
    if (ball->x == player.x && ball->y >= player.y[0] && ball->y <= player.y[PADDLE_HEIGHT - 1]) {
        ballDirX *= -1;
    }
    if (ball->x == ai.x && ball->y >= ai.y[0] && ball->y <= ai.y[PADDLE_HEIGHT - 1]) {
        ballDirX *= -1;  
    }

    // Ball out of bounds
    if (ball->x >= WIDTH) {
        ball->x = WIDTH / 2; // Reset after losing
        ball->y = HEIGHT / 2;
    }
    if (ball->x < 0) {
        ball->x = WIDTH / 2; // Reset after losing
        ball->y = HEIGHT / 2;
    }
}

void moveAiPaddle(Paddle *ai, Ball ball) {
    // A simple AI that follows the ball
    if (ball.y < ai->y[0]) {
        for (int i = 0; i < PADDLE_HEIGHT; i++) {
            if (ai->y[i] > 0) ai->y[i]--;
        }
    } else if (ball.y > ai->y[PADDLE_HEIGHT - 1]) {
        for (int i = 0; i < PADDLE_HEIGHT; i++) {
            if (ai->y[i] < HEIGHT - 1) ai->y[i]++;
        }
    }
    ai->x = WIDTH - 2; // maintain AI paddle position
}

void getInput(Paddle *player) {
    int ch = getch();
    switch (ch) {
        case 'w':
            for (int i = 0; i < PADDLE_HEIGHT; i++) {
                if (player->y[i] > 1) player->y[i]--;
            }
            break;
        case 's':
            for (int i = 0; i < PADDLE_HEIGHT; i++) {
                if (player->y[i] < HEIGHT - 1) player->y[i]++;
            }
            break;
        case 'q':
            exit(0); // Quit the game
    }
}