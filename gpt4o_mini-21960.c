//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define FLOOR '.'
#define PLAYER '@'
#define EMPTY ' '

typedef struct {
    int x, y;
} Player;

void initializeDungeon(char dungeon[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                dungeon[y][x] = WALL; // Create walls
            } else {
                dungeon[y][x] = (rand() % 4 == 0) ? WALL : FLOOR; // Random walls and floors
            }
        }
    }
}

void displayDungeon(char dungeon[HEIGHT][WIDTH], Player player) {
    system("clear"); // Clear the console
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (player.x == x && player.y == y) {
                printf("%c", PLAYER); // Display player
            } else {
                printf("%c", dungeon[y][x]); // Display dungeon
            }
        }
        printf("\n");
    }
}

void movePlayer(char dungeon[HEIGHT][WIDTH], Player* player, char direction) {
    int newX = player->x;
    int newY = player->y;

    switch (direction) {
        case 'w': newY--; break;
        case 's': newY++; break;
        case 'a': newX--; break;
        case 'd': newX++; break;
        default: return;
    }

    // Check for wall
    if (dungeon[newY][newX] != WALL) {
        player->x = newX;
        player->y = newY; // Update player position
    }
}

int main() {
    srand(time(NULL));
    char dungeon[HEIGHT][WIDTH];
    Player player = {1, 1}; // Start position of the player
    char input;

    initializeDungeon(dungeon);

    while (1) {
        displayDungeon(dungeon, player);
        printf("Move (w/a/s/d to move, q to quit): ");
        input = getchar();
        getchar(); // Consume newline character

        if (input == 'q') {
            break; // Quit the game
        }

        movePlayer(dungeon, &player, input);
    }

    printf("Thanks for playing!\n");

    return 0;
}