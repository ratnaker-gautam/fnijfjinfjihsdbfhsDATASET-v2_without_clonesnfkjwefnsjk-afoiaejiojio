//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_WIDTH 1

typedef struct {
    int x, y; // Ball's position
    int dx, dy; // Ball's direction
} Ball;

typedef struct {
    int x, y; // Paddle's position
} Paddle;

Ball ball;
Paddle player, ai;
pthread_mutex_t lock;

void* ai_movement(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        if (ai.y < ball.y) {
            ai.y++;
        } else if (ai.y > ball.y) {
            ai.y--;
        }
        pthread_mutex_unlock(&lock);
        usleep(100000); // control the AI speed
    }
    return NULL;
}

void initialize_game() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = 1;
    ball.dy = 1;

    player.x = 1;
    player.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    ai.x = WIDTH - 2;
    ai.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    pthread_mutex_init(&lock, NULL);
}

void draw_game() {
    clear();

    // Draw paddles
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(player.y + i, player.x, "|");
        mvprintw(ai.y + i, ai.x, "|");
    }

    // Draw ball
    mvprintw(ball.y, ball.x, "O");

    refresh();
}

void update_ball() {
    pthread_mutex_lock(&lock);
    ball.x += ball.dx;
    ball.y += ball.dy;

    // Ball collision with top and bottom walls
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball.dy = -ball.dy;
    }

    // Ball collision with paddles
    if ((ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) ||
        (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT)) {
        ball.dx = -ball.dx;
    }

    // Reset ball if it goes out of bounds
    if (ball.x < 0 || ball.x > WIDTH) {
        ball.x = WIDTH / 2;
        ball.y = HEIGHT / 2;
        ball.dx = 1;
        ball.dy = 1;
    }

    pthread_mutex_unlock(&lock);
}

void player_input() {
    int ch = getch();
    pthread_mutex_lock(&lock);
    if (ch == 'w' && player.y > 0) {
        player.y--;
    } else if (ch == 's' && player.y < HEIGHT - PADDLE_HEIGHT) {
        player.y++;
    }
    pthread_mutex_unlock(&lock);
}

int main() {
    initscr();
    noecho();
    cbreak();
    timeout(100); // Set getch() to timeout
    curs_set(0); // Hide cursor

    initialize_game();

    pthread_t ai_thread;
    pthread_create(&ai_thread, NULL, ai_movement, NULL);

    while (1) {
        player_input();
        update_ball();
        draw_game();
    }

    // Cleanup
    pthread_join(ai_thread, NULL);
    pthread_mutex_destroy(&lock);
    endwin();
    return 0;
}