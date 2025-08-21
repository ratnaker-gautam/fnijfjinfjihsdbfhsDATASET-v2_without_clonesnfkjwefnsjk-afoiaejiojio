//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 50
#define ROOM_SIZE 5

typedef struct {
    int x, y;
    int monsterType; // 0 for none, 1 for goblin, 2 for zombie
} Room;

Room dungeon[MAX_ROOMS];
int roomCount = 0;

void generateDungeon() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        dungeon[i].x = rand() % ROOM_SIZE;
        dungeon[i].y = rand() % ROOM_SIZE;
        dungeon[i].monsterType = (rand() % 3); // 0, 1, or 2
        roomCount++;
    }
}

void printRoom(Room room) {
    const char* monsters[] = { "None", "Goblin", "Zombie" };
    printf("Room at (%d, %d) contains: %s\n", room.x, room.y, monsters[room.monsterType]);
}

void exploreDungeon() {
    for (int i = 0; i < roomCount; i++) {
        printRoom(dungeon[i]);
    }
}

void encounterMonster(int monsterType) {
    switch (monsterType) {
        case 1:
            printf("You encountered a Goblin! Prepare for battle!\n");
            break;
        case 2:
            printf("You encountered a Zombie! It’s time to fight!\n");
            break;
        default:
            printf("This room seems empty.\n");
    }
}

void battle() {
    printf("You fight bravely and defeat the monster!\n");
}

int main() {
    srand(time(NULL));
    
    generateDungeon();
    printf("Welcome to the Procedural Dungeon!\n");
    
    exploreDungeon();
    
    for (int i = 0; i < roomCount; i++) {
        if (dungeon[i].monsterType > 0) { // If there's a monster
            encounterMonster(dungeon[i].monsterType);
            battle();
        }
    }
    
    printf("You have explored all rooms in the dungeon.\n");
    printf("Game Over! Thanks for playing!\n");
    
    return 0;
}