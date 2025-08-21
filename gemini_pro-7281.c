//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
    int dx, dy;
    int size;
} Ball;

typedef struct {
    int x, y;
    int dx, dy;
    int size;
} Player;

typedef struct {
    int score;
    Player player;
} PlayerInfo;

typedef struct {
    Ball ball;
    PlayerInfo p1, p2;
} GameState;

GameState gs;

void init_game() {
    gs.ball.x = WIDTH / 2;
    gs.ball.y = HEIGHT / 2;
    gs.ball.dx = 1;
    gs.ball.dy = 1;
    gs.ball.size = 3;

    gs.p1.player.x = 10;
    gs.p1.player.y = HEIGHT / 2;
    gs.p1.player.dx = 0;
    gs.p1.player.dy = 0;
    gs.p1.player.size = 5;

    gs.p2.player.x = WIDTH - 10;
    gs.p2.player.y = HEIGHT / 2;
    gs.p2.player.dx = 0;
    gs.p2.player.dy = 0;
    gs.p2.player.size = 5;

    gs.p1.score = 0;
    gs.p2.score = 0;
}

void draw_game() {
    system("clear");

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == gs.ball.x && y == gs.ball.y) {
                printf("o");
            } else if (x == gs.p1.player.x && y >= gs.p1.player.y && y < gs.p1.player.y + gs.p1.player.size) {
                printf("|");
            } else if (x == gs.p2.player.x && y >= gs.p2.player.y && y < gs.p2.player.y + gs.p2.player.size) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    printf("Player 1: %d\n", gs.p1.score);
    printf("Player 2: %d\n", gs.p2.score);
}

void update_game() {
    // Update ball position
    gs.ball.x += gs.ball.dx;
    gs.ball.y += gs.ball.dy;

    // Check for collisions with walls
    if (gs.ball.x <= 0 || gs.ball.x >= WIDTH) {
        gs.ball.dx = -gs.ball.dx;
    }
    if (gs.ball.y <= 0 || gs.ball.y >= HEIGHT) {
        gs.ball.dy = -gs.ball.dy;
    }

    // Check for collisions with players
    if (gs.ball.x == gs.p1.player.x && gs.ball.y >= gs.p1.player.y && gs.ball.y < gs.p1.player.y + gs.p1.player.size) {
        gs.ball.dx = -gs.ball.dx;
    }
    if (gs.ball.x == gs.p2.player.x && gs.ball.y >= gs.p2.player.y && gs.ball.y < gs.p2.player.y + gs.p2.player.size) {
        gs.ball.dx = -gs.ball.dx;
    }

    // Check for goals
    if (gs.ball.x < 0) {
        gs.p2.score++;
        init_game();
    }
    if (gs.ball.x > WIDTH) {
        gs.p1.score++;
        init_game();
    }

    // AI for player 2
    if (gs.ball.y > gs.p2.player.y + gs.p2.player.size / 2) {
        gs.p2.player.dy = 1;
    } else if (gs.ball.y < gs.p2.player.y + gs.p2.player.size / 2) {
        gs.p2.player.dy = -1;
    } else {
        gs.p2.player.dy = 0;
    }

    // Update player positions
    gs.p1.player.y += gs.p1.player.dy;
    gs.p2.player.y += gs.p2.player.dy;

    // Clamp player positions
    if (gs.p1.player.y < 0) {
        gs.p1.player.y = 0;
    }
    if (gs.p1.player.y > HEIGHT - gs.p1.player.size) {
        gs.p1.player.y = HEIGHT - gs.p1.player.size;
    }
    if (gs.p2.player.y < 0) {
        gs.p2.player.y = 0;
    }
    if (gs.p2.player.y > HEIGHT - gs.p2.player.size) {
        gs.p2.player.y = HEIGHT - gs.p2.player.size;
    }
}

void *player_1_thread(void *arg) {
    while (1) {
        char c = getchar();

        switch (c) {
            case 'w':
                gs.p1.player.dy = -1;
                break;
            case 's':
                gs.p1.player.dy = 1;
                break;
            case ' ':
                gs.p1.player.dy = 0;
                break;
        }
    }

    return NULL;
}

int main() {
    init_game();

    pthread_t player_1_thread_id;
    pthread_create(&player_1_thread_id, NULL, player_1_thread, NULL);

    while (1) {
        update_game();
        draw_game();
        usleep(10000);
    }

    return 0;
}