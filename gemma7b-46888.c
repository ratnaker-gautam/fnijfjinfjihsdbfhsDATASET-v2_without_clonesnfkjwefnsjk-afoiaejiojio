//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_WIDTH 10
#define BOARD_HEIGHT 20

typedef struct Paddle {
    int x;
    int y;
    int speed_x;
    int speed_y;
} Paddle;

Paddle player;
Paddle ai;

void initialize_paddles() {
    player.x = BOARD_WIDTH / 2 - 10;
    player.y = BOARD_HEIGHT - 10;
    player.speed_x = 0;
    player.speed_y = -1;

    ai.x = 0;
    ai.y = 0;
    ai.speed_x = 1;
    ai.speed_y = -1;
}

void move_paddles() {
    player.x += player.speed_x;
    player.y += player.speed_y;

    ai.x += ai.speed_x;
    ai.y += ai.speed_y;

    if (player.x >= BOARD_WIDTH - 20) {
        player.speed_x = 0;
    } else if (player.x <= 0) {
        player.speed_x = 0;
    }

    if (player.y <= 0) {
        player.speed_y = -1;
    } else if (player.y >= BOARD_HEIGHT - 20) {
        player.speed_y = 0;
    }
}

void draw_board() {
    for (int y = 0; y < BOARD_HEIGHT; y++) {
        for (int x = 0; x < BOARD_WIDTH; x++) {
            if (x == player.x && y == player.y) {
                printf("P");
            } else if (x == ai.x && y == ai.y) {
                printf("A");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    initialize_paddles();

    while (1) {
        move_paddles();
        draw_board();

        if (ai.x >= player.x) {
            ai.speed_x = -1;
        } else if (ai.x <= player.x) {
            ai.speed_x = 1;
        }

        if (ai.y >= player.y) {
            ai.speed_y = -1;
        } else if (ai.y <= player.y) {
            ai.speed_y = 1;
        }

        if (ai.x == player.x && ai.y == player.y) {
            printf("Game Over!\n");
            break;
        }
    }

    return 0;
}