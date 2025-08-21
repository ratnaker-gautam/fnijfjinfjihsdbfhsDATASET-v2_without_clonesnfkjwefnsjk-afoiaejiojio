//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 10
#define MAX_ENEMIES 10
#define MAX_NPCS 10

typedef struct {
    char name[50];
    char description[200];
    int health;
    int attack;
} Enemy;

typedef struct {
    char name[50];
    char description[200];
    int health;
    int attack;
} NPC;

typedef struct {
    char name[50];
    char description[200];
    int health;
    int attack;
} Item;

typedef struct {
    char name[50];
    char description[200];
    int health;
    int attack;
} Room;

void generateEnemies() {
    Enemy enemies[MAX_ENEMIES];
    int i;

    for (i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].name[0] = '\0';
        enemies[i].description[0] = '\0';
        enemies[i].health = 0;
        enemies[i].attack = 0;
    }
}

void generateNPCs() {
    NPC npcs[MAX_NPCS];
    int i;

    for (i = 0; i < MAX_NPCS; i++) {
        npcs[i].name[0] = '\0';
        npcs[i].description[0] = '\0';
        npcs[i].health = 0;
        npcs[i].attack = 0;
    }
}

void generateItems() {
    Item items[MAX_ITEMS];
    int i;

    for (i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].description[0] = '\0';
        items[i].health = 0;
        items[i].attack = 0;
    }
}

void generateRooms() {
    Room rooms[MAX_ROOMS];
    int i;

    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].name[0] = '\0';
        rooms[i].description[0] = '\0';
        rooms[i].health = 0;
        rooms[i].attack = 0;
    }
}

int main() {
    srand(time(NULL));

    generateEnemies();
    generateNPCs();
    generateItems();
    generateRooms();

    return 0;
}