//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define EMPTY ' '
#define WALL '#'
#define PLAYER '@'

char dungeon[HEIGHT][WIDTH];
int playerX = 1, playerY = 1;

void generateDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (rand() % 100 < 30) { // 30% chance to be a wall
                dungeon[y][x] = WALL;
            } else {
                dungeon[y][x] = EMPTY;
            }
        }
    }
    
    // Ensure player can start at a position
    dungeon[playerY][playerX] = PLAYER;
}

void printDungeon() {
    system("clear"); // For Linux, use "clear"
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

void movePlayer(int dx, int dy) {
    int newX = playerX + dx;
    int newY = playerY + dy;

    // Check bounds
    if (newX < 0 || newX >= WIDTH || newY < 0 || newY >= HEIGHT) {
        return;
    }

    // Check for walls
    if (dungeon[newY][newX] == WALL) {
        return;
    }

    // Move player
    dungeon[playerY][playerX] = EMPTY;
    playerX = newX;
    playerY = newY;
    dungeon[playerY][playerX] = PLAYER;
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    generateDungeon();

    while (1) {
        printDungeon();
        printf("Move with WASD (W=Up, A=Left, S=Down, D=Right) or Q to quit:\n");

        char input;
        scanf(" %c", &input);

        if (input == 'q') {
            break;
        } else if (input == 'w') {
            movePlayer(0, -1);
        } else if (input == 's') {
            movePlayer(0, 1);
        } else if (input == 'a') {
            movePlayer(-1, 0);
        } else if (input == 'd') {
            movePlayer(1, 0);
        }
    }

    return 0;
}