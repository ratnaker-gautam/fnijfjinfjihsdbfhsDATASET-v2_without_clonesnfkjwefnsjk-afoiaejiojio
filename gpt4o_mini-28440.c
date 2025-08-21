//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: beginner-friendly
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 3
#define PADDLE_WIDTH 1

typedef struct {
    int x, y;
    int score;
} Player;

typedef struct {
    int x, y;
    int dirX, dirY;
} Ball;

void init();
void draw(Player *player1, Player *player2, Ball *ball);
void update(Player *player1, Player *player2, Ball *ball);
void movePlayer(Player *player, int input);
void aiMove(Player *ai, Ball *ball);
void endGame();

int main() {
    Player player1 = {1, HEIGHT / 2 - PADDLE_HEIGHT / 2, 0};
    Player player2 = {WIDTH - 2, HEIGHT / 2 - PADDLE_HEIGHT / 2, 0};
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};

    init();

    while (1) {
        int input = getch();
        if (input == 'q') break;

        movePlayer(&player1, input);
        aiMove(&player2, &ball);
        update(&player1, &player2, &ball);
        draw(&player1, &player2, &ball);
    }

    endGame();
    return 0;
}

void init() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);
    srand(time(NULL));
    timeout(100);
}

void draw(Player *player1, Player *player2, Ball *ball) {
    clear();
    // Draw paddles
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(player1->y + i, player1->x, '|');
        mvaddch(player2->y + i, player2->x, '|');
    }
    // Draw ball
    mvaddch(ball->y, ball->x, 'O');
    
    // Draw the scores
    mvprintw(0, WIDTH / 2 - 5, "Player: %d  AI: %d", player1->score, player2->score);
    
    refresh();
}

void update(Player *player1, Player *player2, Ball *ball) {
    ball->x += ball->dirX;
    ball->y += ball->dirY;

    // Check for collision with top and bottom
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dirY *= -1; // Reverse direction
    }

    // Check for paddle collision
    if ((ball->x == player1->x && ball->y >= player1->y && ball->y <= player1->y + PADDLE_HEIGHT - 1) ||
        (ball->x == player2->x && ball->y >= player2->y && ball->y <= player2->y + PADDLE_HEIGHT - 1)) {
        ball->dirX *= -1; // Reverse direction on hit
    }

    // Scoring
    if (ball->x <= 0) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->dirX = 1; // Reset ball direction
        player2->score++; // AI scores a point
    } else if (ball->x >= WIDTH - 1) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->dirX = -1; // Reset ball direction
        player1->score++; // Player scores a point
    }
}

void movePlayer(Player *player, int input) {
    switch (input) {
        case KEY_UP:
            if (player->y > 0) player->y--;
            break;
        case KEY_DOWN:
            if (player->y < HEIGHT - PADDLE_HEIGHT) player->y++;
            break;
    }
}

void aiMove(Player *ai, Ball *ball) {
    if (ball->y < ai->y + PADDLE_HEIGHT / 2) {
        if (ai->y > 0) ai->y--; // Move up
    } else if (ball->y > ai->y + PADDLE_HEIGHT / 2) {
        if (ai->y < HEIGHT - PADDLE_HEIGHT) ai->y++; // Move down
    }
}

void endGame() {
    endwin();
    printf("Game Over. Thanks for playing!\n");
}