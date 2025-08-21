//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Game settings
#define MAX_ROOMS 10
#define ROOM_WIDTH 10
#define ROOM_HEIGHT 7

#define EMPTY '.'
#define PLAYER '@'
#define TREASURE 'T'

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char grid[ROOM_HEIGHT][ROOM_WIDTH];
} Room;

Room dungeon[MAX_ROOMS];
Position playerPos;
int numRooms = 0;

void initializeRoom(Room *room) {
    for (int i = 0; i < ROOM_HEIGHT; i++) {
        for (int j = 0; j < ROOM_WIDTH; j++) {
            room->grid[i][j] = EMPTY;
        }
    }
}

void placeTreasure(Room *room) {
    int x = rand() % ROOM_WIDTH;
    int y = rand() % ROOM_HEIGHT;
    room->grid[y][x] = TREASURE;
}

void generateDungeon() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        initializeRoom(&dungeon[i]);
        placeTreasure(&dungeon[i]);
        numRooms++;
    }
}

void printDungeon() {
    printf("Dungeon Layout:\n");
    for (int i = 0; i < numRooms; i++) {
        printf("Room %d:\n", i + 1);
        for (int j = 0; j < ROOM_HEIGHT; j++) {
            for (int k = 0; k < ROOM_WIDTH; k++) {
                if (playerPos.x == k && playerPos.y == j) {
                    printf("%c", PLAYER);
                } else {
                    printf("%c", dungeon[i].grid[j][k]);
                }
            }
            printf("\n");
        }
        printf("\n");
    }
}

void movePlayer(char direction) {
    switch (direction) {
        case 'w': // up
            if (playerPos.y > 0) playerPos.y--;
            break;
        case 's': // down
            if (playerPos.y < ROOM_HEIGHT - 1) playerPos.y++;
            break;
        case 'a': // left
            if (playerPos.x > 0) playerPos.x--;
            break;
        case 'd': // right
            if (playerPos.x < ROOM_WIDTH - 1) playerPos.x++;
            break;
    }
}

bool collectTreasure() {
    for (int i = 0; i < numRooms; i++) {
        if (dungeon[i].grid[playerPos.y][playerPos.x] == TREASURE) {
            dungeon[i].grid[playerPos.y][playerPos.x] = EMPTY;
            printf("You collected a treasure!\n");
            return true;
        }
    }
    return false;
}

int main() {
    srand(time(0));
    playerPos.x = 0;
    playerPos.y = 0;

    generateDungeon();
    printDungeon();
    
    char command;
    while (true) {
        printf("Enter move (w/a/s/d) or q to quit: ");
        scanf(" %c", &command);
        if (command == 'q') {
            break;
        } else {
            movePlayer(command);
            if (collectTreasure()) {
                printDungeon();
            } else {
                printf("No treasure here.\n");
                printDungeon();
            }
        }
    }

    printf("Game Over!\n");
    return 0;
}