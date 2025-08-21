//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <pthread.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_ROWS 3
#define BRICK_COLUMNS 10
#define NUM_BALLS 1
#define MAX_PLAYERS 2

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y, score;
} Paddle;

char bricks[BRICK_ROWS][BRICK_COLUMNS];
Paddle paddles[MAX_PLAYERS];
Ball balls[NUM_BALLS];
int game_running = 1;

void init_game() {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            bricks[i][j] = '#';
        }
    }
    for (int i = 0; i < MAX_PLAYERS; i++) {
        paddles[i].x = (WIDTH / 2) - 2 + 5 * i; // spacing paddles
        paddles[i].y = HEIGHT - 1;
        paddles[i].score = 0;
    }
    balls[0].x = WIDTH / 2;
    balls[0].y = HEIGHT / 2;
}

void draw() {
    clear();
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            mvaddch(i + 1, j + 2, bricks[i][j]);
        }
    }
    for (int i = 0; i < MAX_PLAYERS; i++) {
        mvaddch(paddles[i].y, paddles[i].x, '=');
        mvprintw(0, 2 + i * 5, "Score: %d", paddles[i].score);
    }
    mvaddch(balls[0].y, balls[0].x, 'o');
    refresh();
}

void* ball_movement(void* arg) {
    int direction_x = 1, direction_y = 1;
    while (game_running) {
        usleep(100000); // Control the speed of the ball
        balls[0].x += direction_x;
        balls[0].y += direction_y;

        // Ball collision with walls
        if (balls[0].x <= 1 || balls[0].x >= WIDTH - 1) direction_x *= -1;
        if (balls[0].y <= 0) direction_y *= -1;

        // Ball collision with paddles
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (balls[0].y == paddles[i].y && balls[0].x >= paddles[i].x && balls[0].x <= paddles[i].x + 5) {
                direction_y *= -1;
                paddles[i].score++;
            }
        }
        
        // Check if ball hits the bottom
        if (balls[0].y >= HEIGHT) {
            game_running = 0; // End the game
            break;
        }
        draw();
    }
    return NULL;
}

void* player_control(void* arg) {
    int player_id = *((int*)arg);
    int ch;
    while (game_running) {
        ch = getch();
        switch (ch) {
            case 'a':
                if (paddles[player_id].x > 1) paddles[player_id].x--;
                break;
            case 'd':
                if (paddles[player_id].x < WIDTH - 6) paddles[player_id].x++;
                break;
            case 'q':
                game_running = 0; // Allow player to quit
                break;
        }
        draw();
    }
    return NULL;
}

int main() {
    initscr(); // Initialize ncurses
    noecho(); // Don't echo user input
    cbreak(); // Disable line buffering
    timeout(100); // Non-blocking input

    init_game();

    pthread_t ball_thread;
    pthread_create(&ball_thread, NULL, ball_movement, NULL);

    int player_ids[MAX_PLAYERS] = {0, 1};
    pthread_t players[MAX_PLAYERS];
    
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_create(&players[i], NULL, player_control, &player_ids[i]);
    }

    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }
    
    game_running = 0;
    pthread_join(ball_thread, NULL);

    endwin(); // End ncurses
    printf("Game Over! Player 0 Score: %d, Player 1 Score: %d\n", paddles[0].score, paddles[1].score);
    return 0;
}