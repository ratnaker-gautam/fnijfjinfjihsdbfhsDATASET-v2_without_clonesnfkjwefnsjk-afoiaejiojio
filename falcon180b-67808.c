//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 20
#define MAX_ROOM_SIZE 10
#define MAX_ROOM_ITEMS 5
#define MAX_ENEMIES 5

typedef struct {
    int x, y;
    char symbol;
    int item;
} Room;

typedef struct {
    int x, y;
    char symbol;
    int health;
} Enemy;

int generateDungeon(Room rooms[MAX_ROOMS], Enemy enemies[MAX_ENEMIES]) {
    int numRooms = 0;
    int numEnemies = 0;

    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].x = rand() % MAX_ROOM_SIZE;
        rooms[i].y = rand() % MAX_ROOM_SIZE;
        rooms[i].symbol = rand() % 4 + 1;
        rooms[i].item = rand() % 4 + 1;
        numRooms++;
    }

    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = rand() % MAX_ROOM_SIZE;
        enemies[i].y = rand() % MAX_ROOM_SIZE;
        enemies[i].symbol = 'E';
        enemies[i].health = rand() % 10 + 1;
        numEnemies++;
    }

    return numRooms + numEnemies;
}

void printDungeon(Room rooms[MAX_ROOMS], Enemy enemies[MAX_ENEMIES]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%c ", rooms[i].symbol);
    }

    printf("\n");

    for (int i = 0; i < MAX_ENEMIES; i++) {
        printf("%c ", enemies[i].symbol);
    }

    printf("\n");
}

int main() {
    srand(time(NULL));

    Room rooms[MAX_ROOMS];
    Enemy enemies[MAX_ENEMIES];

    int numRoomsAndEnemies = generateDungeon(rooms, enemies);

    printf("Dungeon generated with %d rooms and %d enemies.\n", numRoomsAndEnemies / 2, numRoomsAndEnemies / 2);

    printDungeon(rooms, enemies);

    return 0;
}