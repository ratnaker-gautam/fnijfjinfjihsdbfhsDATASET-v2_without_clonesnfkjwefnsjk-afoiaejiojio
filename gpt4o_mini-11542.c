//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 50
#define HEIGHT 20

typedef struct {
    int x, y;
    int width, height;
} Paddle;

typedef struct {
    int x, y;
    int vx, vy;
} Ball;

void initialize(Paddle *player, Paddle *ai, Ball *ball) {
    player->x = 1;
    player->y = HEIGHT / 2 - 3;
    player->width = 1;
    player->height = 6;

    ai->x = WIDTH - 2;
    ai->y = HEIGHT / 2 - 3;
    ai->width = 1;
    ai->height = 6;

    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->vx = 1;
    ball->vy = 1;
}

void draw(Paddle player, Paddle ai, Ball ball) {
    clear();
    
    for (int i = 0; i < HEIGHT; i++) {
        mvprintw(i, 0, "|");
        mvprintw(i, WIDTH - 1, "|");
    }

    mvprintw(player.y, player.x, "█");
    for (int i = 1; i < player.height; i++) {
        mvprintw(player.y + i, player.x, "█");
    }

    mvprintw(ai.y, ai.x, "█");
    for (int i = 1; i < ai.height; i++) {
        mvprintw(ai.y + i, ai.x, "█");
    }

    mvprintw(ball.y, ball.x, "●");
    
    refresh();
}

void update_ai(Paddle *ai, Ball ball) {
    if (ball.y < ai->y) {
        ai->y -= 1; // Move up
    } else if (ball.y > ai->y + ai->height - 1) {
        ai->y += 1; // Move down
    }

    // Keep AI within the bounds of the screen
    if (ai->y < 0) ai->y = 0;
    if (ai->y > HEIGHT - ai->height) ai->y = HEIGHT - ai->height;
}

void update_ball(Ball *ball, Paddle player, Paddle ai) {
    ball->x += ball->vx;
    ball->y += ball->vy;

    // Bounce off the top and bottom walls
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->vy *= -1;
    }

    // Paddle Collision
    if (ball->x == player.x + 1 && ball->y >= player.y && ball->y < player.y + player.height) {
        ball->vx *= -1; // Bounce ball back
    }
    if (ball->x == ai.x - 1 && ball->y >= ai.y && ball->y < ai.y + ai.height) {
        ball->vx *= -1; // Bounce ball back
    }

    // Reset ball if it goes off screen
    if (ball->x < 0 || ball->x >= WIDTH) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->vx = (rand() % 2 == 0) ? 1 : -1;
        ball->vy = (rand() % 2 == 0) ? 1 : -1;
    }
}

int main() {
    Paddle player, ai;
    Ball ball;
    char input;

    srand(time(NULL));
    initscr();
    noecho();
    cbreak();
    timeout(100); // Non-blocking getch()
    initialize(&player, &ai, &ball);

    while (1) {
        input = getch();
        if (input == 'q') break; // Quit the game

        // Move player paddle
        if (input == KEY_UP && player.y > 0) {
            player.y -= 1;
        } else if (input == KEY_DOWN && player.y < HEIGHT - player.height) {
            player.y += 1;
        }

        update_ai(&ai, ball);
        update_ball(&ball, player, ai);
        draw(player, ai, ball);
    }

    endwin(); // End ncurses mode
    return 0;
}