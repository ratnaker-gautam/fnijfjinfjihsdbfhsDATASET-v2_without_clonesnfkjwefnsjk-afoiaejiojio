//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define SPACE ' '
#define TREASURE 'T'
#define PLAYER '@'

typedef struct {
    int x;
    int y;
} Position;

char dungeon[HEIGHT][WIDTH];
Position player;
int treasureX, treasureY;

// Function prototypes
void initializeDungeon();
void generateDungeon();
void printDungeon();
void movePlayer(char direction);
int isCollision(int x, int y);
void placeTreasure();

int main() {
    srand(time(NULL)); // Seed for random number generation
    initializeDungeon();
    generateDungeon();
    placeTreasure();

    while (1) {
        printDungeon();
        printf("Use W/A/S/D to move (Q to quit): ");
        char input;
        scanf(" %c", &input);
        
        if (input == 'Q' || input == 'q') break;

        if (input == 'W' || input == 'w') movePlayer('U');
        else if (input == 'A' || input == 'a') movePlayer('L');
        else if (input == 'S' || input == 's') movePlayer('D');
        else if (input == 'D' || input == 'd') movePlayer('R');
    }

    return 0;
}

void initializeDungeon() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            dungeon[i][j] = WALL; // Initially set all to wall
        }
    }
    player.x = 1; // Starting position
    player.y = 1;
    dungeon[player.y][player.x] = PLAYER; // Place player
}

void generateDungeon() {
    for (int i = 1; i < HEIGHT - 1; i++) {
        for (int j = 1; j < WIDTH - 1; j++) {
            if (rand() % 3 == 0) { // 1 in 3 chance to place space
                dungeon[i][j] = SPACE;
            }
        }
    }
}

void printDungeon() {
    system("clear"); // Clear the screen (Linux)
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Check for treasure and print it
            if (i == treasureY && j == treasureX) {
                putchar(TREASURE);
            } else {
                putchar(dungeon[i][j]);
            }
        }
        putchar('\n');
    }
}

void movePlayer(char direction) {
    int newX = player.x;
    int newY = player.y;

    switch (direction) {
        case 'U': newY--; break;  // Move up
        case 'D': newY++; break;  // Move down
        case 'L': newX--; break;  // Move left
        case 'R': newX++; break;  // Move right
    }

    if (!isCollision(newX, newY)) {
        dungeon[player.y][player.x] = SPACE; // Clear old position
        player.x = newX;
        player.y = newY;
        if(newX == treasureX && newY == treasureY) {
            printf("You found the treasure! Game Over.\n");
            exit(0);
        }
        dungeon[player.y][player.x] = PLAYER; // Update player position
    }
}

int isCollision(int x, int y) {
    // Check for collisions with walls or out of bounds
    return (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT || dungeon[y][x] == WALL);
}

void placeTreasure() {
    do {
        treasureX = rand() % (WIDTH - 2) + 1; // Treasure must stay within bounds
        treasureY = rand() % (HEIGHT - 2) + 1;
    } while (dungeon[treasureY][treasureX] != SPACE); // Keep looking until we find a space
}