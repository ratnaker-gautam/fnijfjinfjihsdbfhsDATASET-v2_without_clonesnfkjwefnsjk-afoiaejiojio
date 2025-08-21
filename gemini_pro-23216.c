//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

#define PLAYER_X 5
#define PLAYER_Y 5

#define ENEMY_COUNT 10

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    point pos;
    int hp;
} enemy;

enemy enemies[ENEMY_COUNT];

void init_enemies() {
    for (int i = 0; i < ENEMY_COUNT; i++) {
        enemies[i].pos.x = rand() % WIDTH;
        enemies[i].pos.y = rand() % HEIGHT;
        enemies[i].hp = 100;
    }
}

void draw_enemies() {
    for (int i = 0; i < ENEMY_COUNT; i++) {
        printf("@");
    }
}

void move_enemies() {
    for (int i = 0; i < ENEMY_COUNT; i++) {
        enemies[i].pos.x += rand() % 3 - 1;
        enemies[i].pos.y += rand() % 3 - 1;
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the enemies
    init_enemies();

    // Game loop
    while (1) {
        // Clear the screen
        printf("\033[2J");

        // Draw the player
        printf("@");

        // Draw the enemies
        draw_enemies();

        // Move the enemies
        move_enemies();

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}