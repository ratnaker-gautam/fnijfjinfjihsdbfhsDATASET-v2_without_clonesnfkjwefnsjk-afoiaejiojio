//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

typedef struct Paddle {
    int x, y, speed_x, speed_y;
} Paddle;

Paddle player, ai;

void initialize() {
    player.x = WIDTH / 2 - 10;
    player.y = HEIGHT - 10;
    player.speed_x = 0;
    player.speed_y = -1;

    ai.x = WIDTH / 2 + 10;
    ai.y = HEIGHT - 10;
    ai.speed_x = 0;
    ai.speed_y = -1;
}

void move_paddles() {
    if (player.speed_x > 0) {
        player.x++;
    } else if (player.speed_x < 0) {
        player.x--;
    }

    ai.x = ai.x - ai.speed_x * time(NULL);
    if (ai.x <= 0) {
        ai.speed_x = 1;
    } else if (ai.x >= WIDTH - 1) {
        ai.speed_x = -1;
    }
}

void draw_game() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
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
    initialize();

    while (1) {
        move_paddles();
        draw_game();

        if (player.y <= 0) {
            printf("Game Over! AI wins!");
            break;
        }
    }

    return 0;
}