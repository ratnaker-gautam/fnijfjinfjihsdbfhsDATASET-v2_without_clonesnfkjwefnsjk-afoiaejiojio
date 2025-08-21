//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 10
#define DUNGEON_HEIGHT 10

typedef enum { EMPTY, WALL, PLAYER, LOOT } TileType;

typedef struct {
    int x, y;
} Player;

TileType dungeon[DUNGEON_WIDTH][DUNGEON_HEIGHT];

void initializeDungeon() {
    for (int x = 0; x < DUNGEON_WIDTH; x++) {
        for (int y = 0; y < DUNGEON_HEIGHT; y++) {
            if (rand() % 4 == 0) {
                dungeon[x][y] = WALL;
            } else {
                dungeon[x][y] = EMPTY;
            }
        }
    }
}

void placePlayer(Player* player) {
    while (1) {
        int x = rand() % DUNGEON_WIDTH;
        int y = rand() % DUNGEON_HEIGHT;

        if (dungeon[x][y] == EMPTY) {
            dungeon[x][y] = PLAYER;
            player->x = x;
            player->y = y;
            break;
        }
    }
}

void placeLoot() {
    for (int i = 0; i < 3; i++) {
        while (1) {
            int x = rand() % DUNGEON_WIDTH;
            int y = rand() % DUNGEON_HEIGHT;

            if (dungeon[x][y] == EMPTY) {
                dungeon[x][y] = LOOT;
                break;
            }
        }
    }
}

void displayDungeon(Player player) {
    printf("\nDungeon Status:\n");
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            if (dungeon[x][y] == PLAYER) {
                printf("P ");
            } else if (dungeon[x][y] == WALL) {
                printf("# ");
            } else if (dungeon[x][y] == LOOT) {
                printf("* ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void movePlayer(Player* player, int dx, int dy) {
    int newX = player->x + dx;
    int newY = player->y + dy;

    if (newX >= 0 && newX < DUNGEON_WIDTH && newY >= 0 && newY < DUNGEON_HEIGHT) {
        if (dungeon[newX][newY] != WALL) {
            dungeon[player->x][player->y] = EMPTY;
            player->x = newX;
            player->y = newY;
            if (dungeon[newX][newY] == LOOT) {
                printf("You collected some loot!\n");
                dungeon[newX][newY] = EMPTY;
            }
            dungeon[player->x][player->y] = PLAYER;
        }
    }
}

int main() {
    srand(time(NULL));
    
    Player player;
    initializeDungeon();
    placePlayer(&player);
    placeLoot();

    char command;
    while (1) {
        displayDungeon(player);
        printf("Enter command (w/a/s/d to move, q to quit): ");
        scanf(" %c", &command);

        if (command == 'q') {
            printf("Goodbye!\n");
            break;
        } else if (command == 'w') {
            movePlayer(&player, 0, -1);
        } else if (command == 'a') {
            movePlayer(&player, -1, 0);
        } else if (command == 's') {
            movePlayer(&player, 0, 1);
        } else if (command == 'd') {
            movePlayer(&player, 1, 0);
        }
    }

    return 0;
}