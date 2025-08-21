//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <termios.h>

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 24
#define PLAYER_X 35
#define PLAYER_Y 22
#define ENEMY_COUNT 10

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int health;
} Enemy;

typedef struct {
    Position position;
    int lives;
} Player;

int main() {
    // Initialize the game state
    Enemy enemies[ENEMY_COUNT];
    Player player;
    player.position.x = PLAYER_X;
    player.position.y = PLAYER_Y;
    player.lives = 3;
    for (int i = 0; i < ENEMY_COUNT; i++) {
        enemies[i].position.x = rand() % (SCREEN_WIDTH - 2) + 1;
        enemies[i].position.y = rand() % (SCREEN_HEIGHT - 2) + 1;
        enemies[i].health = 1;
    }

    // Initialize the screen
    char screen[SCREEN_HEIGHT][SCREEN_WIDTH];
    for (int i = 0; i < SCREEN_HEIGHT; i++) {
        for (int j = 0; j < SCREEN_WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }

    // Main game loop
    while (player.lives > 0) {
        // Update the screen
        for (int i = 0; i < SCREEN_HEIGHT; i++) {
            for (int j = 0; j < SCREEN_WIDTH; j++) {
                if (player.position.x == j && player.position.y == i) {
                    screen[i][j] = '^';
                } else if (player.position.x == j && player.position.y == i - 1) {
                    screen[i][j] = 'V';
                } else {
                    screen[i][j] = ' ';
                }
            }
        }
        for (int i = 0; i < ENEMY_COUNT; i++) {
            screen[enemies[i].position.y][enemies[i].position.x] = 'E';
        }

        // Check for input
        char input;
        scanf("%c", &input);
        switch (input) {
            case 'a':
                player.position.x--;
                break;
            case 'd':
                player.position.x++;
                break;
            case 'w':
                player.position.y--;
                break;
            case 's':
                player.position.y++;
                break;
        }

        // Check for collisions
        for (int i = 0; i < ENEMY_COUNT; i++) {
            if (player.position.x == enemies[i].position.x && player.position.y == enemies[i].position.y) {
                player.lives--;
                enemies[i].position.x = rand() % (SCREEN_WIDTH - 2) + 1;
                enemies[i].position.y = rand() % (SCREEN_HEIGHT - 2) + 1;
            }
        }

        // Print the screen
        for (int i = 0; i < SCREEN_HEIGHT; i++) {
            for (int j = 0; j < SCREEN_WIDTH; j++) {
                printf("%c", screen[i][j]);
            }
            printf("\n");
        }
    }

    // Game over
    printf("Game over!\n");
    return 0;
}