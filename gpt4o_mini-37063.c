//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define DUNGEON_WIDTH 20
#define DUNGEON_HEIGHT 10

#define EMPTY ' '
#define WALL '#'
#define PLAYER '@'

typedef struct {
    int x;
    int y;
} Player;

void initialize_dungeon(char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH]) {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            if (i == 0 || i == DUNGEON_HEIGHT-1 || j == 0 || j == DUNGEON_WIDTH-1) {
                dungeon[i][j] = WALL; // Create walls around the edges
            } else {
                dungeon[i][j] = rand() % 8 == 0 ? WALL : EMPTY; // Randomly place walls
            }
        }
    }
}

void print_dungeon(char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH], Player player) {
    system("clear"); // Clear the terminal
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("%c", PLAYER); // Print player position
            } else {
                printf("%c", dungeon[i][j]); // Print dungeon
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for random generation
    char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
    Player player = {1, 1}; // Start player position

    initialize_dungeon(dungeon);

    char command;
    while (1) {
        print_dungeon(dungeon, player);
        printf("Move (w/a/s/d) or q to quit: ");
        scanf(" %c", &command); // Take user input

        // Move player based on input
        int new_x = player.x;
        int new_y = player.y;

        if (command == 'w') new_y--;
        else if (command == 's') new_y++;
        else if (command == 'a') new_x--;
        else if (command == 'd') new_x++;
        else if (command == 'q') break;

        // Check for walls
        if (dungeon[new_y][new_x] != WALL) {
            player.x = new_x; // Update player position
            player.y = new_y;
        }
    }

    printf("Thanks for playing!\n");
    return 0;
}