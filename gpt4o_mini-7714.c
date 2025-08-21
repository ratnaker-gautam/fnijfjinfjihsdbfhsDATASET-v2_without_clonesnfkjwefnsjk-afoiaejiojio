//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define FLOOR '.'
#define PLAYER '@'

char dungeon[HEIGHT][WIDTH];
int playerX, playerY;

void initializeDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            dungeon[y][x] = (rand() % 10 < 3) ? WALL : FLOOR; // 30% chance of wall
        }
    }
    playerX = 1; // start player position
    playerY = 1; // start player position
    dungeon[playerY][playerX] = PLAYER; // place player in the dungeon
}

void printDungeon() {
    system("clear"); // clear the console (use "cls" for Windows)
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

void movePlayer(int deltaX, int deltaY) {
    int newX = playerX + deltaX;
    int newY = playerY + deltaY;
    if (newX >= 0 && newY >= 0 && newX < WIDTH && newY < HEIGHT) {
        if (dungeon[newY][newX] != WALL) {
            dungeon[playerY][playerX] = FLOOR; // clear the old position
            playerX = newX;
            playerY = newY;
            dungeon[playerY][playerX] = PLAYER; // move player to new position
        }
    }
}

void handleInput(char input) {
    switch (input) {
        case 'w': movePlayer(0, -1); break; // up
        case 's': movePlayer(0, 1); break;  // down
        case 'a': movePlayer(-1, 0); break; // left
        case 'd': movePlayer(1, 0); break;  // right
        case 'q': exit(0);                  // quit
    }
}

int main() {
    srand(time(NULL)); // seed the random number generator
    initializeDungeon();

    while (1) {
        printDungeon();
        char input;
        read(STDIN_FILENO, &input, 1); // read single character input
        handleInput(input);
    }

    return 0;
}