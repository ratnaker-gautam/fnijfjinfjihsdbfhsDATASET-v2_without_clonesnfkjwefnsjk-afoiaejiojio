//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 10
#define MAX_ENEMIES 10
#define MAX_NPCS 10

typedef struct {
    char name[50];
    char description[200];
    int hasItem;
    int hasEnemy;
    int hasNPC;
} Room;

typedef struct {
    char name[50];
    char description[200];
} Item;

typedef struct {
    char name[50];
    char description[200];
    int health;
} Enemy;

typedef struct {
    char name[50];
    char description[200];
} NPC;

Room rooms[MAX_ROOMS];
Item items[MAX_ITEMS];
Enemy enemies[MAX_ENEMIES];
NPC npcs[MAX_NPCS];

void generateRooms() {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].hasItem = rand() % 2;
        rooms[i].hasEnemy = rand() % 2;
        rooms[i].hasNPC = rand() % 2;
    }
}

void generateItems() {
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].description[0] = '\0';
    }
}

void generateEnemies() {
    int i;
    for (i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].name[0] = '\0';
        enemies[i].description[0] = '\0';
        enemies[i].health = rand() % 100;
    }
}

void generateNPCs() {
    int i;
    for (i = 0; i < MAX_NPCS; i++) {
        npcs[i].name[0] = '\0';
        npcs[i].description[0] = '\0';
    }
}

void initGame() {
    int i;
    srand(time(NULL));
    generateRooms();
    generateItems();
    generateEnemies();
    generateNPCs();
}

int main() {
    initGame();
    return 0;
}