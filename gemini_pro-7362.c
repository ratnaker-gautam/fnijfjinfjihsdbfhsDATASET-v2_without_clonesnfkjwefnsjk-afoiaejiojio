//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>
#include <time.h>

#define KEY_UP 'w'
#define KEY_DOWN 's'
#define KEY_QUIT 'q'

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Rectangle;

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
    int radius;
} Ball;

typedef struct {
    Rectangle player1;
    Rectangle player2;
    Ball ball;
    int score1;
    int score2;
} GameState;

GameState game_state;

pthread_t player1_thread;
pthread_t player2_thread;
pthread_t ball_thread;
pthread_mutex_t lock;
int running = 1;

void setup() {
    game_state.player1.x = 1;
    game_state.player1.y = 1;
    game_state.player1.width = 1;
    game_state.player1.height = 5;

    game_state.player2.x = 78;
    game_state.player2.y = 1;
    game_state.player2.width = 1;
    game_state.player2.height = 5;

    game_state.ball.x = 40;
    game_state.ball.y = 10;
    game_state.ball.dx = 1;
    game_state.ball.dy = 1;
    game_state.ball.radius = 1;

    game_state.score1 = 0;
    game_state.score2 = 0;
}

void draw() {
    system("clear");

    for (int i = 0; i < game_state.player1.height; i++) {
        printf("|");
        for (int j = 0; j < game_state.player1.width; j++) {
            if (game_state.player1.x + j == game_state.ball.x && game_state.player1.y + i == game_state.ball.y) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("|\n");
    }

    for (int i = 0; i < game_state.player2.height; i++) {
        printf("|");
        for (int j = 0; j < game_state.player2.width; j++) {
            if (game_state.player2.x + j == game_state.ball.x && game_state.player2.y + i == game_state.ball.y) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("|\n");
    }

    printf("\n");

    printf("Score: %d - %d\n", game_state.score1, game_state.score2);
}

void *player1_thread_func(void *arg) {
    char key;
    while (running) {
        key = getchar();
        if (key == KEY_UP) {
            pthread_mutex_lock(&lock);
            if (game_state.player1.y > 0) {
                game_state.player1.y--;
            }
            pthread_mutex_unlock(&lock);
        } else if (key == KEY_DOWN) {
            pthread_mutex_lock(&lock);
            if (game_state.player1.y + game_state.player1.height < 20) {
                game_state.player1.y++;
            }
            pthread_mutex_unlock(&lock);
        } else if (key == KEY_QUIT) {
            running = 0;
            break;
        }
    }
    return NULL;
}

void *player2_thread_func(void *arg) {
    while (running) {
        pthread_mutex_lock(&lock);
        if (game_state.ball.y >= game_state.player2.y && game_state.ball.y <= game_state.player2.y + game_state.player2.height - 1) {
            if (game_state.ball.x == game_state.player2.x - 1) {
                game_state.ball.dx = -game_state.ball.dx;
            }
        } else if (game_state.ball.y < game_state.player2.y) {
            if (game_state.player2.y > 0) {
                game_state.player2.y--;
            }
        } else if (game_state.ball.y > game_state.player2.y + game_state.player2.height - 1) {
            if (game_state.player2.y + game_state.player2.height < 20) {
                game_state.player2.y++;
            }
        }
        pthread_mutex_unlock(&lock);
        usleep(10000);
    }
    return NULL;
}

void *ball_thread_func(void *arg) {
    while (running) {
        pthread_mutex_lock(&lock);
        game_state.ball.x += game_state.ball.dx;
        game_state.ball.y += game_state.ball.dy;

        if (game_state.ball.x <= 0) {
            game_state.score2++;
            game_state.ball.x = 40;
            game_state.ball.y = 10;
            game_state.ball.dx = 1;
            game_state.ball.dy = 1;
        } else if (game_state.ball.x >= 79) {
            game_state.score1++;
            game_state.ball.x = 40;
            game_state.ball.y = 10;
            game_state.ball.dx = -1;
            game_state.ball.dy = 1;
        }

        if (game_state.ball.y <= 0 || game_state.ball.y >= 19) {
            game_state.ball.dy = -game_state.ball.dy;
        }
        pthread_mutex_unlock(&lock);
        usleep(10000);
    }
    return NULL;
}

int main() {
    setup();

    pthread_mutex_init(&lock, NULL);

    pthread_create(&player1_thread, NULL, player1_thread_func, NULL);
    pthread_create(&player2_thread, NULL, player2_thread_func, NULL);
    pthread_create(&ball_thread, NULL, ball_thread_func, NULL);

    while (running) {
        draw();
    }

    pthread_join(player1_thread, NULL);
    pthread_join(player2_thread, NULL);
    pthread_join(ball_thread, NULL);

    pthread_mutex_destroy(&lock);

    return 0;
}