//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef enum { EMPTY, WALL, PLAYER, EXIT } Tile;

typedef struct {
    int x;
    int y;
} Player;

Tile dungeon[HEIGHT][WIDTH];
Player player;

void initializeDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (rand() % 10 < 3) {
                dungeon[y][x] = WALL; // 30% chance of a wall
            } else {
                dungeon[y][x] = EMPTY; // 70% chance of empty space
            }
        }
    }
    
    // Ensure the player starts in an empty space
    do {
        player.x = rand() % WIDTH;
        player.y = rand() % HEIGHT;
    } while (dungeon[player.y][player.x] != EMPTY);
    
    dungeon[player.y][player.x] = PLAYER;

    // Place the exit
    int exitX, exitY;
    do {
        exitX = rand() % WIDTH;
        exitY = rand() % HEIGHT;
    } while (dungeon[exitY][exitX] != EMPTY || (exitX == player.x && exitY == player.y));
    
    dungeon[exitY][exitX] = EXIT;
}

void printDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            switch (dungeon[y][x]) {
                case EMPTY: putchar('.'); break;
                case WALL: putchar('#'); break;
                case PLAYER: putchar('@'); break;
                case EXIT: putchar('X'); break;
            }
        }
        putchar('\n');
    }
}

void movePlayer(int dx, int dy) {
    int newX = player.x + dx;
    int newY = player.y + dy;

    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
        if (dungeon[newY][newX] != WALL) {
            dungeon[player.y][player.x] = EMPTY; // Clear old position
            player.x = newX;
            player.y = newY;
            dungeon[player.y][player.x] = PLAYER; // Set new position
            
            if (dungeon[player.y][player.x] == EXIT) {
                printf("You've found the exit! Game Over.\n");
                exit(0);
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    initializeDungeon();
    
    char command;
    
    while (1) {
        printDungeon();
        printf("Use WASD to move (W=up, A=left, S=down, D=right): ");
        command = getchar();
        while (getchar() != '\n'); // Clean the input buffer

        switch (command) {
            case 'W': movePlayer(0, -1); break; // Move up
            case 'A': movePlayer(-1, 0); break; // Move left
            case 'S': movePlayer(0, 1); break; // Move down
            case 'D': movePlayer(1, 0); break; // Move right
            default: printf("Invalid command!\n");
        }
    }

    return 0;
}