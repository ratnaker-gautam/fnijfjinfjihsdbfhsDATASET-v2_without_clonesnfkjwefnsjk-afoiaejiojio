//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAP_HEIGHT 10
#define MAP_WIDTH 10
#define NUM_TREASURES 5
#define NUM_MONSTERS 3

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int isTreasure;
    int isMonster;
} Cell;

typedef struct {
    Cell map[MAP_HEIGHT][MAP_WIDTH];
    Position playerPos;
    int treasuresCollected;
    int monstersDefeated;
} Game;

void initializeMap(Game *game) {
    srand(time(NULL));
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            game->map[y][x].pos.x = x;
            game->map[y][x].pos.y = y;
            game->map[y][x].isTreasure = 0;
            game->map[y][x].isMonster = 0;
        }
    }

    // Place treasures
    for (int i = 0; i < NUM_TREASURES; i++) {
        int x, y;
        do {
            x = rand() % MAP_WIDTH;
            y = rand() % MAP_HEIGHT;
        } while (game->map[y][x].isTreasure || game->map[y][x].isMonster);
        game->map[y][x].isTreasure = 1;
    }

    // Place monsters
    for (int i = 0; i < NUM_MONSTERS; i++) {
        int x, y;
        do {
            x = rand() % MAP_WIDTH;
            y = rand() % MAP_HEIGHT;
        } while (game->map[y][x].isTreasure || game->map[y][x].isMonster);
        game->map[y][x].isMonster = 1;
    }

    // Initialize player position
    game->playerPos.x = 0;
    game->playerPos.y = 0;
    game->treasuresCollected = 0;
    game->monstersDefeated = 0;
}

void displayMap(Game *game) {
    printf("\nGame Map:\n");
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (game->playerPos.x == x && game->playerPos.y == y) {
                printf("P "); // Player
            } else if (game->map[y][x].isTreasure) {
                printf("T "); // Treasure
            } else if (game->map[y][x].isMonster) {
                printf("M "); // Monster
            } else {
                printf(". "); // Empty Cell
            }
        }
        printf("\n");
    }
    printf("Treasures Collected: %d, Monsters Defeated: %d\n", 
           game->treasuresCollected, game->monstersDefeated);
}

void movePlayer(Game *game, int dx, int dy) {
    int newX = game->playerPos.x + dx;
    int newY = game->playerPos.y + dy;

    if (newX < 0 || newX >= MAP_WIDTH || newY < 0 || newY >= MAP_HEIGHT) {
        printf("Move out of bounds!\n");
        return;
    }

    if (game->map[newY][newX].isTreasure) {
        game->treasuresCollected++;
        printf("You collected a treasure!\n");
    }

    if (game->map[newY][newX].isMonster) {
        game->monstersDefeated++;
        printf("You defeated a monster!\n");
    }

    // Update player position
    game->playerPos.x = newX;
    game->playerPos.y = newY;
}

int main() {
    Game game;
    initializeMap(&game);

    char choice;
    while (1) {
        displayMap(&game);
        printf("Enter move (WASD) or Q to quit: ");
        choice = getchar();
        getchar(); // Clear newline
        switch (choice) {
            case 'W': case 'w':
                movePlayer(&game, 0, -1);
                break;
            case 'A': case 'a':
                movePlayer(&game, -1, 0);
                break;
            case 'S': case 's':
                movePlayer(&game, 0, 1);
                break;
            case 'D': case 'd':
                movePlayer(&game, 1, 0);
                break;
            case 'Q': case 'q':
                printf("Thanks for playing!\n");
                return 0;
            default:
                printf("Invalid choice! Use W, A, S, D or Q.\n");
                break;
        }
    }
    return 0;
}