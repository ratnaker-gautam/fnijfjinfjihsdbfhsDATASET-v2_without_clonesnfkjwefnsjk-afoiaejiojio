//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define PLAYER '@'
#define WALL '#'
#define PATH '.'
#define ENEMY 'E'
#define TREASURE '$'
#define MAX_ENEMIES 10
#define MAX_TREASURES 5

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    char symbol;
} Tile;

Tile dungeon[HEIGHT][WIDTH];
int playerX, playerY;
int numEnemies, numTreasures;

void initDungeon() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            dungeon[i][j].symbol = WALL;
        }
    }
    dungeon[0][0].symbol = PATH;
    playerX = 0;
    playerY = 0;
    numEnemies = rand() % MAX_ENEMIES + 1;
    numTreasures = rand() % MAX_TREASURES + 1;
}

void generateEnemies() {
    for (int i = 0; i < numEnemies; i++) {
        int x, y;
        do {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        } while (dungeon[y][x].symbol!= PATH);
        dungeon[y][x].symbol = ENEMY;
    }
}

void generateTreasures() {
    for (int i = 0; i < numTreasures; i++) {
        int x, y;
        do {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        } while (dungeon[y][x].symbol!= PATH);
        dungeon[y][x].symbol = TREASURE;
    }
}

void printDungeon() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", dungeon[i][j].symbol);
        }
        printf("\n");
    }
}

int main() {
    initDungeon();
    generateEnemies();
    generateTreasures();
    printDungeon();

    return 0;
}