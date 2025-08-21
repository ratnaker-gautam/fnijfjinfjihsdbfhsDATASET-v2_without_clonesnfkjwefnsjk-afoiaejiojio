//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define MONSTER '@'
#define TREASURE '$'
#define EMPTY '.'

typedef struct {
    int x;
    int y;
} Position;

char dungeon[HEIGHT][WIDTH];

void initializeDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            dungeon[y][x] = EMPTY; 
        }
    }
}

void generateTreasure() {
    int tx = rand() % (WIDTH - 2) + 1;
    int ty = rand() % (HEIGHT - 2) + 1;
    dungeon[ty][tx] = TREASURE;
}

void generateMonsters(int count) {
    for (int i = 0; i < count; i++) {
        int mx = rand() % (WIDTH - 2) + 1;
        int my = rand() % (HEIGHT - 2) + 1;

        if (dungeon[my][mx] == EMPTY) {
            dungeon[my][mx] = MONSTER; 
        } else {
            i--; // Retry if cell is not empty
        }
    }
}

void printDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

Position player;

void initializePlayer() {
    player.x = WIDTH / 2; // Player starts in the center
    player.y = HEIGHT / 2;
}

void movePlayer(char direction) {
    switch (direction) {
        case 'w': if (player.y > 0) player.y--; break;  // Up
        case 's': if (player.y < HEIGHT - 1) player.y++; break; // Down
        case 'a': if (player.x > 0) player.x--; break;  // Left
        case 'd': if (player.x < WIDTH - 1) player.x++; break; // Right
    }

    // Check for encounters
    if (dungeon[player.y][player.x] == MONSTER) {
        printf("You encountered a monster! You will need to fight!\n");
        // Monster encounter logic could be added here
    } else if (dungeon[player.y][player.x] == TREASURE) {
        printf("You found a treasure!\n");
        dungeon[player.y][player.x] = EMPTY; // Remove treasure after collecting
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    initializeDungeon();
    generateTreasure();
    generateMonsters(5);
    initializePlayer();

    char input;
    while (1) {
        system("clear"); // Clear screen
        printDungeon();
        printf("Player position: (%d, %d)\n", player.x, player.y);
        printf("Enter command (w/a/s/d to move, q to quit): ");
        scanf(" %c", &input);

        if (input == 'q') {
            break;
        }

        movePlayer(input);
    }

    printf("Thank you for playing!\n");
    return 0;
}