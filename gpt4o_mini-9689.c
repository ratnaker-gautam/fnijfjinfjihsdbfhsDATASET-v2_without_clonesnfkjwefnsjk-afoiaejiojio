//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define EMPTY ' '
#define PLAYER 'P'
#define TREASURE 'T'

char dungeon[HEIGHT][WIDTH];
int playerX, playerY;

void initializeDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            dungeon[y][x] = EMPTY;
        }
    }

    // Create walls around the dungeon
    for (int x = 0; x < WIDTH; x++) {
        dungeon[0][x] = WALL;
        dungeon[HEIGHT - 1][x] = WALL;
    }
    for (int y = 0; y < HEIGHT; y++) {
        dungeon[y][0] = WALL;
        dungeon[y][WIDTH - 1] = WALL;
    }

    // Randomly place some walls
    for (int i = 0; i < (WIDTH * HEIGHT) / 5; i++) {
        int x = rand() % (WIDTH - 2) + 1;
        int y = rand() % (HEIGHT - 2) + 1;
        dungeon[y][x] = WALL;
    }

    // Place the treasure
    int treasureX, treasureY;
    do {
        treasureX = rand() % (WIDTH - 2) + 1;
        treasureY = rand() % (HEIGHT - 2) + 1;
    } while (dungeon[treasureY][treasureX] == WALL);
    dungeon[treasureY][treasureX] = TREASURE;

    // Place the player
    do {
        playerX = rand() % (WIDTH - 2) + 1;
        playerY = rand() % (HEIGHT - 2) + 1;
    } while (dungeon[playerY][playerX] != EMPTY);
    dungeon[playerY][playerX] = PLAYER;
}

void displayDungeon() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

void movePlayer(int newX, int newY) {
    if (dungeon[newY][newX] != WALL) {
        dungeon[playerY][playerX] = EMPTY; // Clear previous position
        playerX = newX;
        playerY = newY;
        if (dungeon[playerY][playerX] == TREASURE) {
            printf("You found a treasure! Congratulations!\n");
            exit(0);
        }
        dungeon[playerY][playerX] = PLAYER; // Update player position
    }
}

int main() {
    srand(time(NULL));
    initializeDungeon();

    char command;
    while (1) {
        displayDungeon();
        printf("Move (WASD): ");
        scanf(" %c", &command);

        switch (command) {
            case 'w': case 'W':
                movePlayer(playerX, playerY - 1);
                break;
            case 'a': case 'A':
                movePlayer(playerX - 1, playerY);
                break;
            case 's': case 'S':
                movePlayer(playerX, playerY + 1);
                break;
            case 'd': case 'D':
                movePlayer(playerX + 1, playerY);
                break;
            default:
                printf("Invalid move! Use WASD to move.\n");
                break;
        }
    }

    return 0;
}