//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define ENEMY_COUNT 10
#define PLAYER_WIDTH 5

char grid[HEIGHT][WIDTH];
int player_x, player_lives;
int enemy_x[ENEMY_COUNT], enemy_y[ENEMY_COUNT], enemy_speed;

void init_game() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = ' ';
        }
    }

    player_x = WIDTH / 2;
    player_lives = 3;

    for (int i = 0; i < ENEMY_COUNT; i++) {
        enemy_x[i] = rand() % WIDTH;
        enemy_y[i] = rand() % HEIGHT;
        enemy_speed = 1;
    }
}

void draw_grid() {
    printf("\033[2J"); // Clear screen
    printf("\033[H");  // Move cursor to home position

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", grid[y][x]);
        }
        printf("\n");
    }

    printf("Lives: %d\n", player_lives);
}

void update_enemies() {
    for (int i = 0; i < ENEMY_COUNT; i++) {
        enemy_x[i] += enemy_speed;
        if (enemy_x[i] < 0 || enemy_x[i] >= WIDTH) {
            enemy_speed *= -1;
        }
    }
}

void handle_input() {
    char input = getchar();
    switch (input) {
    case 'a':
        player_x--;
        break;
    case 'd':
        player_x++;
        break;
    case 'q':
        exit(0);
        break;
    }
}

void check_collisions() {
    for (int i = 0; i < ENEMY_COUNT; i++) {
        if (grid[enemy_y[i]][enemy_x[i]] == 'P') {
            player_lives--;
            grid[enemy_y[i]][enemy_x[i]] = ' ';
        }
    }
}

int main() {
    srand(time(NULL));
    init_game();

    while (player_lives > 0) {
        draw_grid();
        update_enemies();
        handle_input();
        check_collisions();
    }

    printf("Game over!\n");
    return 0;
}