//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_MONSTERS 10
#define NUM_TREASURES 5

char dungeon[HEIGHT][WIDTH];
int playerX, playerY;
int monsterX[NUM_MONSTERS], monsterY[NUM_MONSTERS];
int treasureX[NUM_TREASURES], treasureY[NUM_TREASURES];

void initializeDungeon() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            dungeon[i][j] = '.';
        }
    }
    playerX = HEIGHT / 2;
    playerY = WIDTH / 2;
    dungeon[playerX][playerY] = '@';
}

void placeMonsters() {
    for (int i = 0; i < NUM_MONSTERS; i++) {
        do {
            monsterX[i] = rand() % HEIGHT;
            monsterY[i] = rand() % WIDTH;
        } while (dungeon[monsterX[i]][monsterY[i]] != '.');
        dungeon[monsterX[i]][monsterY[i]] = 'M';
    }
}

void placeTreasures() {
    for (int i = 0; i < NUM_TREASURES; i++) {
        do {
            treasureX[i] = rand() % HEIGHT;
            treasureY[i] = rand() % WIDTH;
        } while (dungeon[treasureX[i]][treasureY[i]] != '.');
        dungeon[treasureX[i]][treasureY[i]] = '$';
    }
}

void printDungeon() {
    system("clear"); // Use "cls" for Windows
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", dungeon[i][j]);
        }
        printf("\n");
    }
}

void movePlayer(int newX, int newY) {
    if (newX >= 0 && newX < HEIGHT && newY >= 0 && newY < WIDTH) {
        if (dungeon[newX][newY] == '$') {
            printf("You found a treasure!\n");
        } else if (dungeon[newX][newY] == 'M') {
            printf("A monster attacks you!\n");
        }
        dungeon[playerX][playerY] = '.';
        playerX = newX;
        playerY = newY;
        dungeon[playerX][playerY] = '@';
    }
}

int main() {
    srand(time(NULL));
    initializeDungeon();
    placeMonsters();
    placeTreasures();

    char input;
    while (true) {
        printDungeon();
        printf("Move (w/a/s/d): ");
        scanf(" %c", &input);

        switch (input) {
            case 'w': movePlayer(playerX - 1, playerY); break;
            case 's': movePlayer(playerX + 1, playerY); break;
            case 'a': movePlayer(playerX, playerY - 1); break;
            case 'd': movePlayer(playerX, playerY + 1); break;
            case 'q': 
                printf("Exiting the game...\n");
                return 0;
            default: 
                printf("Invalid move! Use w/a/s/d to move.\n");
                break;
        }
    }
    return 0;
}