//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DUNGEON_SIZE 10
#define PLAYER_SYMBOL '@'
#define EMPTY_SPACE '.'
#define TREASURE_SYMBOL '$'
#define ENEMY_SYMBOL 'E'

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int isAlive;
} Enemy;

typedef struct {
    int x, y;
} Treasure;

char dungeon[DUNGEON_SIZE][DUNGEON_SIZE];
Player player;
Enemy enemies[5];
Treasure treasure;

void initializeDungeon() {
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            dungeon[i][j] = EMPTY_SPACE;
        }
    }
}

void placePlayer() {
    player.x = rand() % DUNGEON_SIZE;
    player.y = rand() % DUNGEON_SIZE;
    dungeon[player.y][player.x] = PLAYER_SYMBOL;
}

void placeEnemies() {
    for (int i = 0; i < 5; i++) {
        int x, y;
        do {
            x = rand() % DUNGEON_SIZE;
            y = rand() % DUNGEON_SIZE;
        } while ((x == player.x && y == player.y) || dungeon[y][x] != EMPTY_SPACE);
        
        enemies[i].x = x;
        enemies[i].y = y;
        enemies[i].isAlive = 1;
        dungeon[y][x] = ENEMY_SYMBOL;
    }
}

void placeTreasure() {
    int x, y;
    do {
        x = rand() % DUNGEON_SIZE;
        y = rand() % DUNGEON_SIZE;
    } while ((x == player.x && y == player.y) || dungeon[y][x] != EMPTY_SPACE);

    treasure.x = x;
    treasure.y = y;
    dungeon[y][x] = TREASURE_SYMBOL;
}

void printDungeon() {
    printf("\nDungeon Layout:\n");
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            printf("%c ", dungeon[i][j]);
        }
        printf("\n");
    }
}

void movePlayer(int dx, int dy) {
    int newX = player.x + dx;
    int newY = player.y + dy;

    if (newX >= 0 && newX < DUNGEON_SIZE && newY >= 0 && newY < DUNGEON_SIZE) {
        if (dungeon[newY][newX] == EMPTY_SPACE) {
            dungeon[player.y][player.x] = EMPTY_SPACE;
            player.x = newX;
            player.y = newY;
            dungeon[player.y][player.x] = PLAYER_SYMBOL;
        } else if (dungeon[newY][newX] == TREASURE_SYMBOL) {
            printf("You found a treasure!\n");
            dungeon[player.y][player.x] = EMPTY_SPACE;
            player.x = newX;
            player.y = newY;
            printf("Congratulations! You've collected the treasure!\n");
        } else if (dungeon[newY][newX] == ENEMY_SYMBOL) {
            printf("You encountered an enemy! Prepare for battle.\n");
            dungeon[player.y][player.x] = EMPTY_SPACE;
            player.x = newX;
            player.y = newY;
            printf("You have defeated the enemy!\n");
            dungeon[player.y][player.x] = PLAYER_SYMBOL;
        }
    }
}

int main() {
    srand(time(NULL));
    initializeDungeon();
    placePlayer();
    placeEnemies();
    placeTreasure();
    
    char command;
    while (1) {
        printDungeon();
        printf("Move (w/a/s/d) or quit (q): ");
        scanf(" %c", &command);
        
        if (command == 'q') {
            printf("You exited the dungeon.\n");
            break;
        } else if (command == 'w') {
            movePlayer(0, -1);
        } else if (command == 's') {
            movePlayer(0, 1);
        } else if (command == 'a') {
            movePlayer(-1, 0);
        } else if (command == 'd') {
            movePlayer(1, 0);
        }
    }
    return 0;
}