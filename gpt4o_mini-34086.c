//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SPEED 1

typedef struct {
    int x, y;
    int dir_x, dir_y;
} Ball;

typedef struct {
    int x, y;
    int score;
} Paddle;

void init_game(Ball *ball, Paddle *player, Paddle *opponent) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dir_x = (rand() % 2 == 0) ? 1 : -1;
    ball->dir_y = (rand() % 2 == 0) ? 1 : -1;

    player->x = 2;
    player->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    player->score = 0;

    opponent->x = WIDTH - 3;
    opponent->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    opponent->score = 0;
}

void draw(Ball *ball, Paddle *player, Paddle *opponent) {
    clear();
    mvprintw(ball->y, ball->x, "O");
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(player->y + i, player->x, "#");
        mvprintw(opponent->y + i, opponent->x, "#");
    }
    mvprintw(0, WIDTH / 2 - 5, "Player: %d | Opponent: %d", player->score, opponent->score);
    refresh();
}

void move_ball(Ball *ball, Paddle *player, Paddle *opponent) {
    ball->x += ball->dir_x;
    ball->y += ball->dir_y;

    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dir_y *= -1; // Bounce off top and bottom
    }

    if (ball->x <= player->x + 1 && ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT) {
        ball->dir_x = 1; // Hit player paddle
    } else if (ball->x >= opponent->x - 1 && ball->y >= opponent->y && ball->y < opponent->y + PADDLE_HEIGHT) {
        ball->dir_x = -1; // Hit opponent paddle
    } else if (ball->x <= 0) {
        opponent->score++;
        init_game(ball, player, opponent); // Reset game
    } else if (ball->x >= WIDTH) {
        player->score++;
        init_game(ball, player, opponent); // Reset game
    }
}

void move_opponent(Ball *ball, Paddle *opponent) {
    if (ball->y < opponent->y) {
        opponent->y = (opponent->y > 0) ? opponent->y - BALL_SPEED : 0; // Move up
    } else if (ball->y > opponent->y + PADDLE_HEIGHT - 1) {
        opponent->y = (opponent->y < HEIGHT - PADDLE_HEIGHT) ? opponent->y + BALL_SPEED : HEIGHT - PADDLE_HEIGHT; // Move down
    }
}

void handle_input(Paddle *player) {
    int ch = getch();
    switch (ch) {
        case 'w':
            player->y = (player->y > 0) ? player->y - BALL_SPEED : 0; // Move up
            break;
        case 's':
            player->y = (player->y < HEIGHT - PADDLE_HEIGHT) ? player->y + BALL_SPEED : HEIGHT - PADDLE_HEIGHT; // Move down
            break;
    }
}

int main() {
    srand(time(NULL));
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE); // Non-blocking input

    Ball ball;
    Paddle player, opponent;
    init_game(&ball, &player, &opponent);

    while (1) {
        draw(&ball, &player, &opponent);
        move_ball(&ball, &player, &opponent);
        move_opponent(&ball, &opponent);
        handle_input(&player);
        usleep(100000); // Control game speed
    }

    endwin();
    return 0;
}