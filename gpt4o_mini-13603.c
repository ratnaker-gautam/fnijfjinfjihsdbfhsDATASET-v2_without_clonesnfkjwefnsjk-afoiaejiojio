//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_NAME_LENGTH 20
#define MAX_ITEMS 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    int power;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attack;
    Item loot[MAX_ITEMS];
    int loot_count;
} Entity;

typedef struct {
    char description[MAX_NAME_LENGTH];
    Entity entities[MAX_ITEMS];
    int entity_count;
} Room;

Room rooms[MAX_ROOMS];
int roomCount = 0;

void generateItem(Item* item) {
    const char* itemNames[] = {"Potion", "Sword", "Shield", "Amulet", "Ring"};
    item->power = rand() % 10 + 1;
    strcpy(item->name, itemNames[rand() % 5]);
}

void generateEntity(Entity* entity) {
    const char* entityNames[] = {"Goblin", "Orc", "Troll", "Wizard", "Phantom"};
    entity->health = (rand() % 20) + 1;
    entity->attack = (rand() % 5) + 1;
    strcpy(entity->name, entityNames[rand() % 5]);
    entity->loot_count = rand() % MAX_ITEMS;
    for (int i = 0; i < entity->loot_count; i++) {
        generateItem(&entity->loot[i]);
    }
}

void generateRoom(Room* room) {
    const char* roomDescriptions[] = {
        "A dimly lit chamber",
        "A vast hall with ancient murals",
        "A narrow corridor with whispers",
        "A treasure-filled vault",
        "An eerie dungeon filled with shadows"
    };
    room->entity_count = rand() % MAX_ITEMS;
    strcpy(room->description, roomDescriptions[rand() % 5]);
    for (int i = 0; i < room->entity_count; i++) {
        generateEntity(&room->entities[i]);
    }
}

void printRoom(const Room* room) {
    printf("Room Description: %s\n", room->description);
    for (int i = 0; i < room->entity_count; i++) {
        printf("Entity: %s, Health: %d, Attack: %d\n", room->entities[i].name, room->entities[i].health, room->entities[i].attack);
        for (int j = 0; j < room->entities[i].loot_count; j++) {
            printf("  Loot: %s (Power: %d)\n", room->entities[i].loot[j].name, room->entities[i].loot[j].power);
        }
    }
}

void generateDungeon() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        generateRoom(&rooms[i]);
        roomCount++;
    }
}

void gameLoop() {
    srand(time(0));
    generateDungeon();
    for (int i = 0; i < roomCount; i++) {
        printRoom(&rooms[i]);
        printf("\n");
    }
}

int main() {
    printf("Welcome to the Mind-Bending Dungeon!\n\n");
    gameLoop();
    return 0;
}