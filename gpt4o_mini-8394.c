//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40

typedef struct {
    int x, y; // Position in this dreamscape
    int width, height; // Size of our confusing existence
} Paddle;

typedef struct {
    int x, y; // The enigmatic orb
    int dir_x, dir_y; // The unpredictable vector of destiny
} Ball;

void initialDreamscape() {
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    timeout(100);
}

void drawPaddle(Paddle *paddle) {
    for (int i = 0; i < paddle->height; i++) {
        mvprintw(paddle->y + i, paddle->x, "#");
    }
}

void drawBall(Ball *ball) {
    mvprintw(ball->y, ball->x, "O");
}

void clearScreen() {
    clear();
}

void handlePaddleMovement(Paddle *paddle, int input) {
    if (input == KEY_UP && paddle->y > 0) {
        paddle->y--;
    } else if (input == KEY_DOWN && paddle->y + paddle->height < HEIGHT) {
        paddle->y++;
    }
}

void updateBall(Ball *ball, Paddle *player, Paddle *opponent) {
    ball->x += ball->dir_x;
    ball->y += ball->dir_y;

    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dir_y = -ball->dir_y; // Reflecting the orb's emotional state
    }

    if (ball->x == player->x + 1 && ball->y >= player->y && ball->y < player->y + player->height) {
        ball->dir_x = -1; // The player has touched fate
    }
    
    if (ball->x == opponent->x - 1 && ball->y >= opponent->y && ball->y < opponent->y + opponent->height) {
        ball->dir_x = 1; // The AI's ethereal counterpart responds
    }

    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->x = WIDTH / 2; // Rebirth of the orb
        ball->y = HEIGHT / 2;
        ball->dir_x = (rand() % 2) ? 1 : -1; // Embrace the chaos
        ball->dir_y = (rand() % 2) ? 1 : -1;
    }
}

void handleAI(Paddle *opponent, Ball *ball) {
    if (ball->y < opponent->y) {
        if (opponent->y > 0) opponent->y--;
    } else if (ball->y > opponent->y + opponent->height - 1) {
        if (opponent->y + opponent->height < HEIGHT) opponent->y++;
    }
}

int main() {
    srand(time(NULL)); // Keystrokes of the universe
    initialDreamscape();

    Paddle player = { 1, HEIGHT / 2 - 2, 1, 4 }; // Represents human struggle
    Paddle opponent = { WIDTH - 2, HEIGHT / 2 - 2, 1, 4 }; // Reflections of self
    Ball ball = { WIDTH / 2, HEIGHT / 2, 1, 1 }; // The existence of chaos

    while (1) {
        // The ticking clock of input
        int input = getch();
        clearScreen();

        // Movement within the boundary of dreams
        handlePaddleMovement(&player, input);
        handleAI(&opponent, &ball);
        updateBall(&ball, &player, &opponent);

        drawPaddle(&player);
        drawPaddle(&opponent);
        drawBall(&ball);

        refresh(); // Twist and turn in the surreal
        usleep(50000); // Pause before the next dream
    }

    endwin(); // Exit the dream
    return 0;
}