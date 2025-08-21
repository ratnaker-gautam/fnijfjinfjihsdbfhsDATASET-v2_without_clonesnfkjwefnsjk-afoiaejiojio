//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_SIZE 5
#define PLAYER 'P'
#define WALL '#'
#define EMPTY ' '
#define KEY 'K'
#define EXIT 'E'

typedef struct {
    int x;
    int y;
} Position;

char dungeon[DUNGEON_SIZE][DUNGEON_SIZE];
Position player;
int keysCollected = 0;

void initializeDungeon() {
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            if (rand() % 5 == 0) {
                dungeon[i][j] = WALL;  // Random walls
            } else {
                dungeon[i][j] = EMPTY;
            }
        }
    }
    
    // Place player
    player.x = rand() % DUNGEON_SIZE;
    player.y = rand() % DUNGEON_SIZE;
    while (dungeon[player.x][player.y] == WALL) {
        player.x = rand() % DUNGEON_SIZE;
        player.y = rand() % DUNGEON_SIZE;
    }
    dungeon[player.x][player.y] = PLAYER;

    // Place keys
    for (int i = 0; i < 3; i++) {
        int x = rand() % DUNGEON_SIZE;
        int y = rand() % DUNGEON_SIZE;
        while (dungeon[x][y] != EMPTY) {
            x = rand() % DUNGEON_SIZE;
            y = rand() % DUNGEON_SIZE;
        }
        dungeon[x][y] = KEY;
    }

    // Place exit
    int exit_x = rand() % DUNGEON_SIZE;
    int exit_y = rand() % DUNGEON_SIZE;
    while (dungeon[exit_x][exit_y] != EMPTY) {
        exit_x = rand() % DUNGEON_SIZE;
        exit_y = rand() % DUNGEON_SIZE;
    }
    dungeon[exit_x][exit_y] = EXIT;
}

void displayDungeon() {
    printf("Dungeon Layout:\n");
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            printf("%c ", dungeon[i][j]);
        }
        printf("\n");
    }
    printf("Keys collected: %d\n", keysCollected);
}

void movePlayer(char direction) {
    Position newPos = player;
    
    switch(direction) {
        case 'w': newPos.x--; break; // Move up
        case 's': newPos.x++; break; // Move down
        case 'a': newPos.y--; break; // Move left
        case 'd': newPos.y++; break; // Move right
        default: printf("Invalid move! Use w/a/s/d.\n"); return;
    }

    if (newPos.x < 0 || newPos.x >= DUNGEON_SIZE || newPos.y < 0 || newPos.y >= DUNGEON_SIZE) {
        printf("You hit a wall!\n");
        return;
    }

    if (dungeon[newPos.x][newPos.y] == WALL) {
        printf("You hit a wall!\n");
        return;
    }

    // Update player position
    dungeon[player.x][player.y] = EMPTY;
    player = newPos;

    if (dungeon[player.x][player.y] == KEY) {
        keysCollected++;
        printf("You found a key!\n");
    } else if (dungeon[player.x][player.y] == EXIT) {
        if (keysCollected > 0) {
            printf("You escaped the dungeon with %d keys! You win!\n", keysCollected);
            exit(0);
        } else {
            printf("You need at least one key to exit!\n");
        }
    }
    
    dungeon[player.x][player.y] = PLAYER;
}

int main() {
    srand(time(NULL));
    initializeDungeon();

    while (1) {
        displayDungeon();
        printf("Move (w/a/s/d): ");
        char direction;
        scanf(" %c", &direction);
        movePlayer(direction);
    }
    
    return 0;
}