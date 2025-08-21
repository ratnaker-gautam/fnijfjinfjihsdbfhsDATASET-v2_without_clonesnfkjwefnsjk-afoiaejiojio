//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define EMPTY ' '
#define WALL '#'
#define PLAYER '@'
#define TREASURE '$'

char dungeon[HEIGHT][WIDTH];
int playerX, playerY;

void initializeDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                dungeon[y][x] = WALL;
            } else {
                dungeon[y][x] = EMPTY;
            }
        }
    }
}

void generateTreasures(int count) {
    for (int i = 0; i < count; i++) {
        int x, y;
        do {
            x = rand() % (WIDTH - 2) + 1;
            y = rand() % (HEIGHT - 2) + 1;
        } while (dungeon[y][x] != EMPTY);
        dungeon[y][x] = TREASURE;
    }
}

void placePlayer() {
    playerX = 1;
    playerY = 1;
    dungeon[playerY][playerX] = PLAYER;
}

void drawDungeon() {
    system("clear"); // Use "cls" for Windows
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

    if (dungeon[newY][newX] != WALL) {
        if (dungeon[newY][newX] == TREASURE) {
            printf("You found a treasure!\n");
            dungeon[newY][newX] = EMPTY; // Remove the treasure
        }
        dungeon[playerY][playerX] = EMPTY; // Empty previous position
        playerX = newX;
        playerY = newY;
        dungeon[playerY][playerX] = PLAYER; // Set new position
    }
}

void handleInput(char input) {
    switch (input) {
        case 'w': movePlayer(0, -1); break; // Up
        case 's': movePlayer(0, 1); break;  // Down
        case 'a': movePlayer(-1, 0); break; // Left
        case 'd': movePlayer(1, 0); break;  // Right
        case 'q': exit(0); // Quit
        default: printf("Invalid input! Use w/a/s/d to move, q to quit.\n");
    }
}

int main() {
    srand(time(NULL));
    
    initializeDungeon();
    generateTreasures(5);
    placePlayer();
    
    while (1) {
        drawDungeon();
        char input;
        printf("Move (w/a/s/d) or quit (q): ");
        input = getchar();
        getchar(); // Consume newline
        handleInput(input);
    }

    return 0;
}