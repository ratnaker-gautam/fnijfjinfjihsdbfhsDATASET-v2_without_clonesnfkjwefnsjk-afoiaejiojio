//GPT-4o-mini DATASET v1.0 Category: Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_SIZE 5
#define MAX_TREASURES 5
#define MAX_TRAPS 3

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    int x;
    int y;
} Treasure;

typedef struct {
    int x;
    int y;
} Trap;

void initializeDungeon(char dungeon[DUNGEON_SIZE][DUNGEON_SIZE]);

void placeTreasures(char dungeon[DUNGEON_SIZE][DUNGEON_SIZE], Treasure treasures[], int count);
void placeTraps(char dungeon[DUNGEON_SIZE][DUNGEON_SIZE], Trap traps[], int count);

void displayDungeon(char dungeon[DUNGEON_SIZE][DUNGEON_SIZE], Player player);
int movePlayer(char dungeon[DUNGEON_SIZE][DUNGEON_SIZE], Player *player, int direction, Treasure treasures[], int *treasuresCollected);

int main() {
    char dungeon[DUNGEON_SIZE][DUNGEON_SIZE];
    Player player = {0, 0};
    Treasure treasures[MAX_TREASURES];
    Trap traps[MAX_TRAPS];
    int treasuresCollected = 0;
    int gameRunning = 1;

    srand(time(NULL));

    initializeDungeon(dungeon);
    placeTreasures(dungeon, treasures, MAX_TREASURES);
    placeTraps(dungeon, traps, MAX_TRAPS);

    while (gameRunning) {
        displayDungeon(dungeon, player);
        printf("Treasures collected: %d\n", treasuresCollected);
        printf("Move (1: up, 2: down, 3: left, 4: right, 0: exit): ");
        int move;
        scanf("%d", &move);

        if (move == 0) {
            gameRunning = 0;
            printf("Exiting the game. Thanks for playing!\n");
            break;
        }

        int result = movePlayer(dungeon, &player, move, treasures, &treasuresCollected);
        if (result == -1) {
            printf("You hit a trap! Game Over.\n");
            gameRunning = 0;
        } else if (result == 1) {
            printf("You found a treasure!\n");
        }
    }

    return 0;
}

void initializeDungeon(char dungeon[DUNGEON_SIZE][DUNGEON_SIZE]) {
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            dungeon[i][j] = '.';
        }
    }
}

void placeTreasures(char dungeon[DUNGEON_SIZE][DUNGEON_SIZE], Treasure treasures[], int count) {
    for (int i = 0; i < count; i++) {
        int x, y;
        do {
            x = rand() % DUNGEON_SIZE;
            y = rand() % DUNGEON_SIZE;
        } while (dungeon[x][y] != '.');
        dungeon[x][y] = 'T';
        treasures[i] = (Treasure){x, y};
    }
}

void placeTraps(char dungeon[DUNGEON_SIZE][DUNGEON_SIZE], Trap traps[], int count) {
    for (int i = 0; i < count; i++) {
        int x, y;
        do {
            x = rand() % DUNGEON_SIZE;
            y = rand() % DUNGEON_SIZE;
        } while (dungeon[x][y] != '.');
        dungeon[x][y] = 'X';
        traps[i] = (Trap){x, y};
    }
}

void displayDungeon(char dungeon[DUNGEON_SIZE][DUNGEON_SIZE], Player player) {
    printf("\nDungeon:\n");
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            if (i == player.x && j == player.y) {
                printf("P ");  // Player indicator
            } else {
                printf("%c ", dungeon[i][j]);
            }
        }
        printf("\n");
    }
}

int movePlayer(char dungeon[DUNGEON_SIZE][DUNGEON_SIZE], Player *player, int direction, Treasure treasures[], int *treasuresCollected) {
    int newX = player->x;
    int newY = player->y;

    switch (direction) {
        case 1: // up
            newX--;
            break;
        case 2: // down
            newX++;
            break;
        case 3: // left
            newY--;
            break;
        case 4: // right
            newY++;
            break;
        default:
            return 0;
    }

    if (newX < 0 || newX >= DUNGEON_SIZE || newY < 0 || newY >= DUNGEON_SIZE) {
        printf("You hit a wall and can't move!\n");
        return 0;
    }

    player->x = newX;
    player->y = newY;

    if (dungeon[newX][newY] == 'T') {
        dungeon[newX][newY] = '.'; // Remove the treasure
        (*treasuresCollected)++;
        return 1; // Treasure collected
    } else if (dungeon[newX][newY] == 'X') {
        return -1; // Hit a trap
    }

    return 0; // Just moved
}