//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25
#define PADDLE_WIDTH 5
#define BALL_SPEED 1

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

Paddle player1, player2;
Ball ball;
pthread_mutex_t mutex;

void init_game() {
    player1.x = 0;
    player1.y = HEIGHT / 2 - PADDLE_WIDTH / 2;
    player2.x = WIDTH - PADDLE_WIDTH;
    player2.y = HEIGHT / 2 - PADDLE_WIDTH / 2;
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = BALL_SPEED;
    ball.dy = BALL_SPEED;
}

void *player1_thread(void *arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        int key = getchar();
        pthread_mutex_unlock(&mutex);
        switch (key) {
            case 'w':
                if (player1.y > 0)
                    player1.y--;
                break;
            case 's':
                if (player1.y < HEIGHT - PADDLE_WIDTH)
                    player1.y++;
                break;
        }
    }
}

void *player2_thread(void *arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        int key = getchar();
        pthread_mutex_unlock(&mutex);
        switch (key) {
            case 'i':
                if (player2.y > 0)
                    player2.y--;
                break;
            case 'k':
                if (player2.y < HEIGHT - PADDLE_WIDTH)
                    player2.y++;
                break;
        }
    }
}

void *ball_thread(void *arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        ball.x += ball.dx;
        ball.y += ball.dy;
        if (ball.x < 0 || ball.x > WIDTH) {
            ball.dx = -ball.dx;
        }
        if (ball.y < 0 || ball.y > HEIGHT) {
            ball.dy = -ball.dy;
        }
        if (ball.x == player1.x + PADDLE_WIDTH &&
            ball.y >= player1.y && ball.y <= player1.y + PADDLE_WIDTH) {
            ball.dx = -ball.dx;
        }
        if (ball.x == player2.x &&
            ball.y >= player2.y && ball.y <= player2.y + PADDLE_WIDTH) {
            ball.dx = -ball.dx;
        }
        pthread_mutex_unlock(&mutex);
        usleep(10000);
    }
}

void draw_game() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == player1.x + PADDLE_WIDTH || j == player2.x) {
                printf("|");
            } else if (i == player1.y || i == player1.y + PADDLE_WIDTH - 1) {
                printf("-");
            } else if (i == player2.y || i == player2.y + PADDLE_WIDTH - 1) {
                printf("-");
            } else if (i == ball.y && j == ball.x) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    pthread_t player1_tid, player2_tid, ball_tid;
    pthread_mutex_init(&mutex, NULL);
    init_game();
    pthread_create(&player1_tid, NULL, player1_thread, NULL);
    pthread_create(&player2_tid, NULL, player2_thread, NULL);
    pthread_create(&ball_tid, NULL, ball_thread, NULL);
    while (1) {
        pthread_mutex_lock(&mutex);
        draw_game();
        pthread_mutex_unlock(&mutex);
        usleep(10000);
    }
    pthread_join(player1_tid, NULL);
    pthread_join(player2_tid, NULL);
    pthread_join(ball_tid, NULL);
    pthread_mutex_destroy(&mutex);
    return 0;
}