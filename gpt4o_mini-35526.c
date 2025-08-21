//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define PLAYER '@'
#define WALL '#'
#define EMPTY '.'

char dungeon[HEIGHT][WIDTH];
int playerX = 1, playerY = 1;

// Function to initialize the dungeon with walls and empty spaces
void initDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                dungeon[y][x] = WALL; // Create walls around the dungeon
            } else {
                dungeon[y][x] = (rand() % 4 == 0) ? WALL : EMPTY; // Randomly place walls
            }
        }
    }
    dungeon[playerY][playerX] = PLAYER; // Place player in the dungeon
}

// Function to display the dungeon
void displayDungeon() {
    system("clear"); // clear the terminal screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

// Function to handle player movement
void movePlayer(int deltaX, int deltaY) {
    int newX = playerX + deltaX;
    int newY = playerY + deltaY;

    if (dungeon[newY][newX] != WALL) {
        dungeon[playerY][playerX] = EMPTY; // Leave the current position
        playerX = newX;
        playerY = newY;
        dungeon[playerY][playerX] = PLAYER; // Move the player
    }
}

// Main function
int main() {
    srand(time(0)); // Seed the random number generator
    initDungeon();

    char input;
    
    while (1) {
        displayDungeon();
        printf("Use WASD to move (Q to quit): ");
        scanf(" %c", &input);

        if (input == 'q' || input == 'Q') {
            printf("Thanks for playing!\n");
            break;
        }

        switch (input) {
            case 'w': movePlayer(0, -1); break; // Move up
            case 's': movePlayer(0, 1); break;  // Move down
            case 'a': movePlayer(-1, 0); break; // Move left
            case 'd': movePlayer(1, 0); break;  // Move right
            default: printf("Invalid command!\n");
        }
    }

    return 0;
}