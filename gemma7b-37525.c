//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 20

#define invader_WIDTH 5
#define invader_HEIGHT 3

#define BULLET_WIDTH 2
#define BULLET_HEIGHT 1

#define BORDER_WIDTH 2

typedef struct invader {
    int x;
    int y;
    int direction;
    int speed;
} invader_t;

typedef struct bullet {
    int x;
    int y;
    int direction;
    int speed;
} bullet_t;

invader_t invaders[MAX_WIDTH * MAX_HEIGHT];
bullet_t bullets[MAX_WIDTH * MAX_HEIGHT];

void draw_border() {
    for (int x = 0; x < MAX_WIDTH; x++) {
        for (int y = 0; y < MAX_HEIGHT; y++) {
            if (x == 0 || x == MAX_WIDTH - 1 || y == 0 || y == MAX_HEIGHT - 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }

        printf("\n");
    }
}

void draw_invaders() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        if (invaders[i].x != -1) {
            printf("%c", invaders[i].direction == 1 ? '>' : '<');
        } else {
            printf(" ");
        }
    }

    printf("\n");
}

void draw_bullets() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        if (bullets[i].x != -1) {
            printf("%c", bullets[i].direction == 1 ? '|' : '-');
        } else {
            printf(" ");
        }
    }

    printf("\n");
}

int main() {
    // Initialize the invaders and bullets
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        invaders[i].x = -1;
        invaders[i].y = -1;
        bullets[i].x = -1;
        bullets[i].y = -1;
    }

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    int game_over = 0;
    while (!game_over) {
        draw_border();
        draw_invaders();
        draw_bullets();

        // Move the invaders
        for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
            if (invaders[i].x != -1) {
                invaders[i].x += invaders[i].direction * invaders[i].speed;
            }
        }

        // Move the bullets
        for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
            if (bullets[i].x != -1) {
                bullets[i].x += bullets[i].direction * bullets[i].speed;
            }
        }

        // Check if the invaders have reached the border
        for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
            if (invaders[i].x < 0 || invaders[i].x >= MAX_WIDTH) {
                invaders[i].direction *= -1;
            }
        }

        // Check if the bullets have hit an invader
        for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
            for (int j = 0; j < MAX_WIDTH * MAX_HEIGHT; j++) {
                if (bullets[i].x == invaders[j].x && bullets[i].y == invaders[j].y) {
                    invaders[j].x = -1;
                    bullets[i].x = -1;
                }
            }
        }

        // Check if the invaders have reached the bottom of the screen
        for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
            if (invaders[i].y >= MAX_HEIGHT - 1) {
                game_over = 1;
            }
        }

        // Pause the game
        sleep(0.1);
    }

    // Game over message
    printf("Game over!");

    return 0;
}