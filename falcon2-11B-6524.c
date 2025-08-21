//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <math.h>

// Constants
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define PLAYER_SPEED 2
#define PLAYER_HEIGHT 20
#define PLAYER_WIDTH 20
#define PLAYER_COLOR '*'
#define PLAYER_START_X (SCREEN_WIDTH / 2) - (PLAYER_WIDTH / 2)
#define PLAYER_START_Y (SCREEN_HEIGHT / 2) - (PLAYER_HEIGHT / 2)
#define ENEMY_SPEED 1
#define ENEMY_HEIGHT 20
#define ENEMY_WIDTH 20
#define ENEMY_COLOR '#'
#define ENEMY_START_X (SCREEN_WIDTH / 2) - (ENEMY_WIDTH / 2)
#define ENEMY_START_Y (SCREEN_HEIGHT / 2) - (ENEMY_HEIGHT / 2)
#define NUM_ENEMIES 5

// Global Variables
int player_x, player_y;
int player_score = 0;
int enemy_x[NUM_ENEMIES], enemy_y[NUM_ENEMIES];
int enemy_speed = 1;
int game_over = 0;

void draw_screen() {
    printf("\033[2J"); // Clear screen
    printf("\033[H"); // Move cursor to top-left corner
    printf("Score: %d\n", player_score);
    for (int i = 0; i < SCREEN_WIDTH; i++) {
        for (int j = 0; j < SCREEN_HEIGHT; j++) {
            if (i == player_x && j == player_y) {
                printf("%c", PLAYER_COLOR);
            } else if (i >= enemy_x[0] && i <= enemy_x[NUM_ENEMIES - 1] && j >= enemy_y[0] && j <= enemy_y[NUM_ENEMIES - 1]) {
                printf("%c", ENEMY_COLOR);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    player_x += dx;
    player_y += dy;
}

void draw_player() {
    printf("%c", PLAYER_COLOR);
    printf("\n");
}

void draw_enemy() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        printf("%c", ENEMY_COLOR);
        printf("\n");
    }
}

void move_enemy(int i) {
    enemy_x[i] += enemy_speed;
    if (enemy_x[i] >= SCREEN_WIDTH) {
        enemy_speed = -1;
        game_over = 1;
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    while (!game_over) {
        draw_screen();
        move_player(0, PLAYER_SPEED);
        for (int i = 0; i < NUM_ENEMIES; i++) {
            move_enemy(i);
            if (enemy_x[i] == player_x) {
                player_score += 1;
                enemy_x[i] = ENEMY_START_X;
                enemy_y[i] = ENEMY_START_Y;
            }
        }
        draw_player();
        draw_enemy();
        sleep(1);
    }

    printf("Game Over!\n");
    printf("Score: %d\n", player_score);

    return 0;
}