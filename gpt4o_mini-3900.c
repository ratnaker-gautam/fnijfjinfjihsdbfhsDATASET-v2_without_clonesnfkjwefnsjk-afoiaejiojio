//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_ENEMIES 5

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    int x;
    int y;
} Enemy;

char map[MAP_HEIGHT][MAP_WIDTH];
Player player;
Enemy enemies[MAX_ENEMIES];
int enemyCount = 0;

void initializeMap() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == 0 || i == MAP_HEIGHT - 1 || j == 0 || j == MAP_WIDTH - 1) {
                map[i][j] = '#'; // Wall
            } else {
                map[i][j] = '.'; // Open Space
            }
        }
    }
}

void placePlayer() {
    player.x = MAP_WIDTH / 2;
    player.y = MAP_HEIGHT / 2;
}

void spawnEnemies() {
    while (enemyCount < MAX_ENEMIES) {
        int x = rand() % (MAP_WIDTH - 2) + 1; // Avoid walls
        int y = rand() % (MAP_HEIGHT - 2) + 1; // Avoid walls

        if (map[y][x] == '.') {
            enemies[enemyCount].x = x;
            enemies[enemyCount].y = y;
            enemyCount++;
            map[y][x] = 'E'; // Place enemy
        }
    }
}

void drawMap() {
    system("clear"); // Clear console (use cls for Windows)
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("P "); // Player representation
            } else {
                printf("%c ", map[i][j]);
            }
        }
        printf("\n");
    }
}

void movePlayer(int dx, int dy) {
    int newX = player.x + dx;
    int newY = player.y + dy;

    if (map[newY][newX] != '#') {
        player.x = newX;
        player.y = newY;
    }
}

char getUserInput() {
    char input;
    printf("Enter command (WASD to move, Q to quit): ");
    scanf(" %c", &input);
    return input;
}

void gameLoop() {
    char command;
    while (1) {
        drawMap();
        command = getUserInput();

        if (command == 'q' || command == 'Q') {
            printf("Exiting game...\n");
            break;
        } else if (command == 'w' || command == 'W') {
            movePlayer(0, -1);
        } else if (command == 's' || command == 'S') {
            movePlayer(0, 1);
        } else if (command == 'a' || command == 'A') {
            movePlayer(-1, 0);
        } else if (command == 'd' || command == 'D') {
            movePlayer(1, 0);
        } else {
            printf("Invalid command!\n");
        }
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    initializeMap();
    placePlayer();
    spawnEnemies();
    gameLoop();
    
    return 0;
}