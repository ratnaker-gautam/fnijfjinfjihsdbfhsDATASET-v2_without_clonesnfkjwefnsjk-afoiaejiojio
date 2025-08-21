//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>

#define DUNGEON_SIZE 10
#define NUM_MONSTERS 5

char dungeon[DUNGEON_SIZE][DUNGEON_SIZE];
int playerX, playerY;

void initializeDungeon();
void printDungeon();
void placeMonsters(int count);
void recursiveGenerate(int x, int y, int depth);
bool isInBounds(int x, int y);
void movePlayer(char direction);
bool encounterMonster();

int main() {
    srand(time(NULL));
    playerX = playerY = 1;  // Player starts at position (1,1)

    initializeDungeon();
    placeMonsters(NUM_MONSTERS);
    recursiveGenerate(playerX, playerY, 0);

    while (true) {
        printDungeon();
        char move;
        printf("Move (W/A/S/D): ");
        scanf(" %c", &move);

        movePlayer(move);
        if (encounterMonster()) {
            printf("You encountered a monster! You fight bravely!\n");
            sleep(1); // Simulating fight delay
        }
    }

    return 0;
}

void initializeDungeon() {
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            dungeon[i][j] = '#'; // Wall
        }
    }
    dungeon[playerX][playerY] = 'P'; // Player
}

void printDungeon() {
    printf("\nDungeon layout:\n");
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            printf("%c ", dungeon[i][j]);
        }
        printf("\n");
    }
}

void placeMonsters(int count) {
    for (int i = 0; i < count; i++) {
        int x, y;
        do {
            x = rand() % DUNGEON_SIZE;
            y = rand() % DUNGEON_SIZE;
        } while (dungeon[x][y] != '#'); // Place monster on wall
        dungeon[x][y] = 'M'; // Monster
    }
}

void recursiveGenerate(int x, int y, int depth) {
    if (depth > 4 || !isInBounds(x, y) || dungeon[x][y] != '#') {
        return; // Stop recursion
    }
    
    dungeon[x][y] = '.'; // Create floor
    depth++;

    // Randomly choose directions to recurse
    int directions[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    for (int i = 0; i < 4; i++) {
        int dir = rand() % 4;
        recursiveGenerate(x + directions[dir][0], y + directions[dir][1], depth);
    }
}

bool isInBounds(int x, int y) {
    return x >= 0 && x < DUNGEON_SIZE && y >= 0 && y < DUNGEON_SIZE;
}

void movePlayer(char direction) {
    int newX = playerX;
    int newY = playerY;

    switch (direction) {
    case 'w': case 'W': newX -= 1; break; // Up
    case 's': case 'S': newX += 1; break; // Down
    case 'a': case 'A': newY -= 1; break; // Left
    case 'd': case 'D': newY += 1; break; // Right
    default: printf("Invalid move! Use W/A/S/D.\n"); return;
    }

    if (isInBounds(newX, newY) && dungeon[newX][newY] != '#') {
        dungeon[playerX][playerY] = '.'; // Leave previous position
        playerX = newX;
        playerY = newY;
        dungeon[playerX][playerY] = 'P'; // Update player position
    } else {
        printf("You can't move there!\n");
    }
}

bool encounterMonster() {
    return dungeon[playerX][playerY] == 'M'; // Check for monster at player position
}