//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ENEMIES 5

typedef enum { EMPTY, WALL, PLAYER, ENEMY } Tile;

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    int x;
    int y;
} Enemy;

Tile dungeon[HEIGHT][WIDTH];
Player player;
Enemy enemies[MAX_ENEMIES];
int enemyCount = 0;

void initializeDungeon() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 4 == 0) {
                dungeon[i][j] = WALL; // 25% chance of a wall
            } else {
                dungeon[i][j] = EMPTY;
            }
        }
    }

    // Place player
    player.x = rand() % WIDTH;
    player.y = rand() % HEIGHT;
    dungeon[player.y][player.x] = PLAYER;

    // Generate enemies
    while (enemyCount < MAX_ENEMIES) {
        int ex = rand() % WIDTH;
        int ey = rand() % HEIGHT;
        if (dungeon[ey][ex] == EMPTY) {
            enemies[enemyCount].x = ex;
            enemies[enemyCount].y = ey;
            dungeon[ey][ex] = ENEMY;
            enemyCount++;
        }
    }
}

void drawDungeon() {
    system("clear"); // Clear the terminal screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            switch (dungeon[i][j]) {
                case EMPTY: printf(". "); break;
                case WALL: printf("# "); break;
                case PLAYER: printf("P "); break;
                case ENEMY: printf("E "); break;
            }
        }
        printf("\n");
    }
}

void movePlayer(int dx, int dy) {
    int newX = player.x + dx;
    int newY = player.y + dy;

    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
        if (dungeon[newY][newX] == EMPTY) {
            dungeon[player.y][player.x] = EMPTY; // Leave the old position
            player.x = newX;
            player.y = newY;
            dungeon[newY][newX] = PLAYER; // Move to new position
        } else if (dungeon[newY][newX] == ENEMY) {
            printf("Encountered an enemy! Battle!\n");
            // Simple combat: remove enemy
            dungeon[newY][newX] = PLAYER; // Move player to enemy's position
            dungeon[player.y][player.x] = EMPTY; // Leave old position
            player.x = newX;
            player.y = newY;
            enemyCount--;
            printf("You defeated an enemy!\n");
        }
    }
}

void handleInput(char input) {
    switch (input) {
        case 'w': movePlayer(0, -1); break; // Up
        case 's': movePlayer(0, 1); break;  // Down
        case 'a': movePlayer(-1, 0); break; // Left
        case 'd': movePlayer(1, 0); break;  // Right
        case 'q': exit(0); // Quit game
    }
}

int main() {
    srand(time(NULL));
    initializeDungeon();

    char input;
    while (1) {
        drawDungeon();
        printf("Enter movement (w/a/s/d) or q to quit: ");
        input = getchar();
        getchar(); // Consume newline character
        handleInput(input);
    }

    return 0;
}