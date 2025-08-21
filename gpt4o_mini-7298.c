//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: paranoid
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_SIZE 4

typedef struct {
    int x, y;
    int dy; // Change in y
    int score;
} Paddle;

typedef struct {
    int x, y;
    int vx, vy; // Velocity in x and y
} Ball;

void initGame(Paddle *paddle1, Paddle *paddle2, Ball *ball) {
    paddle1->x = 1;
    paddle1->y = HEIGHT / 2 - PADDLE_SIZE / 2;
    paddle1->dy = 0;
    paddle1->score = 0;

    paddle2->x = WIDTH - 2;
    paddle2->y = HEIGHT / 2 - PADDLE_SIZE / 2;
    paddle2->dy = 0;
    paddle2->score = 0;

    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->vx = (rand() % 2 == 0) ? 1 : -1; // Random direction
    ball->vy = (rand() % 2 == 0) ? 1 : -1; // Random direction
}

void draw(Paddle *paddle1, Paddle *paddle2, Ball *ball) {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        mvprintw(i, 0, "|");
        mvprintw(i, WIDTH - 1, "|");
    }

    for (int i = 0; i < PADDLE_SIZE; i++) {
        mvprintw(paddle1->y + i, paddle1->x, "#");
        mvprintw(paddle2->y + i, paddle2->x, "#");
    }

    mvprintw(ball->y, ball->x, "O");
    mvprintw(0, WIDTH / 2 - 5, "Player: %d AI: %d", paddle1->score, paddle2->score);
    refresh();
}

void updatePaddle(Paddle *paddle, int input) {
    if (input == 'w' && paddle->y > 0) {
        paddle->y--;
    } else if (input == 's' && paddle->y < HEIGHT - PADDLE_SIZE) {
        paddle->y++;
    }
}

void updateBall(Ball *ball, Paddle *paddle1, Paddle *paddle2) {
    ball->x += ball->vx;
    ball->y += ball->vy;

    // Ball collision with top/bottom
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->vy = -ball->vy; // Reverse direction
    }
    // Ball collision with paddles
    if ((ball->x == paddle1->x + 1 && ball->y >= paddle1->y && ball->y < paddle1->y + PADDLE_SIZE) ||
        (ball->x == paddle2->x - 1 && ball->y >= paddle2->y && ball->y < paddle2->y + PADDLE_SIZE)) {
        ball->vx = -ball->vx; // Reverse direction
    }
    // Scoring
    if (ball->x <= 0) {
        paddle2->score++;
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->vx = -ball->vx; // Randomize direction
    } else if (ball->x >= WIDTH - 1) {
        paddle1->score++;
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->vx = -ball->vx; // Randomize direction
    }
}

void aiMove(Paddle *aiPaddle, Ball *ball) {
    if (ball->y < aiPaddle->y) {
        aiPaddle->y = (aiPaddle->y > 0) ? aiPaddle->y - 1 : 0;
    } else if (ball->y > aiPaddle->y + PADDLE_SIZE - 1) {
        aiPaddle->y = (aiPaddle->y < HEIGHT - PADDLE_SIZE) ? aiPaddle->y + 1 : HEIGHT - PADDLE_SIZE;
    }
}

int main() {
    srand(time(NULL));
    initscr();
    cbreak();
    noecho();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    curs_set(0);

    Paddle player, ai;
    Ball ball;
    initGame(&player, &ai, &ball);

    while (1) {
        int input = getch();
        if (input == 'q') break;

        updatePaddle(&player, input);
        aiMove(&ai, &ball);
        updateBall(&ball, &player, &ai);
        draw(&player, &ai, &ball);
        usleep(50000); // Adjusts game speed, makes it playable
    }

    endwin();
    return 0;
}