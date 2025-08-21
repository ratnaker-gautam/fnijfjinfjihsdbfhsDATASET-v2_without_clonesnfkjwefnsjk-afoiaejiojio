//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define PLAYER_X 10
#define PLAYER_Y 10
#define ENEMY_COUNT 10
#define MAX_SPEED 5

typedef struct {
    int x, y;
    int speed_x, speed_y;
} Entity;

Entity player;
Entity enemies[ENEMY_COUNT];
char grid[HEIGHT][WIDTH];

void init_game() {
    srand(time(NULL));

    // Initialize player
    player.x = PLAYER_X;
    player.y = PLAYER_Y;
    player.speed_x = 0;
    player.speed_y = 0;

    // Initialize enemies
    for (int i = 0; i < ENEMY_COUNT; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = rand() % HEIGHT;
        enemies[i].speed_x = (rand() % (MAX_SPEED * 2)) - MAX_SPEED;
        enemies[i].speed_y = (rand() % (MAX_SPEED * 2)) - MAX_SPEED;
    }

    // Initialize grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
}

void draw_game() {
    // Clear screen
    printf("\033[2J");

    // Draw grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void update_game() {
    // Move player
    player.x += player.speed_x;
    player.y += player.speed_y;

    // Check for player-enemy collision
    for (int i = 0; i < ENEMY_COUNT; i++) {
        if (player.x == enemies[i].x && player.y == enemies[i].y) {
            // Player dies
            printf("Game Over!\n");
            exit(0);
        }
    }

    // Move enemies
    for (int i = 0; i < ENEMY_COUNT; i++) {
        enemies[i].x += enemies[i].speed_x;
        enemies[i].y += enemies[i].speed_y;

        // Check for enemy-wall collision
        if (enemies[i].x < 0 || enemies[i].x >= WIDTH) {
            enemies[i].speed_x *= -1;
        }
        if (enemies[i].y < 0 || enemies[i].y >= HEIGHT) {
            enemies[i].speed_y *= -1;
        }
    }

    // Update grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
    grid[player.y][player.x] = '@';
    for (int i = 0; i < ENEMY_COUNT; i++) {
        grid[enemies[i].y][enemies[i].x] = 'E';
    }
}

void handle_input() {
    char input;
    scanf(" %c", &input);

    switch (input) {
        case 'w':
            player.speed_y = -1;
            player.speed_x = 0;
            break;
        case 's':
            player.speed_y = 1;
            player.speed_x = 0;
            break;
        case 'a':
            player.speed_x = -1;
            player.speed_y = 0;
            break;
        case 'd':
            player.speed_x = 1;
            player.speed_y = 0;
            break;
        case 'q':
            exit(0);
            break;
    }
}

int main() {
    init_game();

    while (1) {
        handle_input();
        update_game();
        draw_game();
        usleep(100000);
    }

    return 0;
}