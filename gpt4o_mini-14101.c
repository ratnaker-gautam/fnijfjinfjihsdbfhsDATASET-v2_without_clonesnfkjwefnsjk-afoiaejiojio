//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10
#define TREASURE_COUNT 3
#define PITFALL_COUNT 3

typedef struct {
    int x;
    int y;
} Position;

char dungeon[WIDTH][HEIGHT];

void initialize_dungeon() {
    // Fill the dungeon with empty spaces
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            dungeon[i][j] = '.';
        }
    }
}

void place_treasures() {
    for (int i = 0; i < TREASURE_COUNT; i++) {
        int x, y;
        do {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        } while (dungeon[x][y] != '.'); // Ensure not to place on top of other items
        dungeon[x][y] = 'T'; // T for Treasure
    }
}

void place_pitfalls() {
    for (int i = 0; i < PITFALL_COUNT; i++) {
        int x, y;
        do {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        } while (dungeon[x][y] != '.'); // Ensure not to place on top of other items
        dungeon[x][y] = 'P'; // P for Pitfall
    }
}

void display_dungeon(Position player) {
    printf("\nDungeon Level:\n");
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (i == player.x && j == player.y) {
                printf("Y "); // Y for You
            } else {
                printf("%c ", dungeon[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(0)); // Seed for random number generation
    initialize_dungeon();
    place_treasures();
    place_pitfalls();

    Position player = {0, 0}; // Start player at top-left corner
    char move;

    while (1) {
        display_dungeon(player);
        
        printf("Choose your move (W/A/S/D): ");
        scanf(" %c", &move);

        // Update player position
        if (move == 'W' && player.x > 0) player.x--;
        else if (move == 'A' && player.y > 0) player.y--;
        else if (move == 'S' && player.x < WIDTH - 1) player.x++;
        else if (move == 'D' && player.y < HEIGHT - 1) player.y++;

        // Check for treasures and pitfalls
        if (dungeon[player.x][player.y] == 'T') {
            printf("\n🎉 You found a treasure! 🎉\n");
            dungeon[player.x][player.y] = '.'; // Remove treasure once found
        } else if (dungeon[player.x][player.y] == 'P') {
            printf("\n😱 You fell into a pitfall! 😱\n");
            break; // Game over
        }
    }

    printf("\nGame Over! Thanks for playing in this whimsical world!\n");
    return 0;
}