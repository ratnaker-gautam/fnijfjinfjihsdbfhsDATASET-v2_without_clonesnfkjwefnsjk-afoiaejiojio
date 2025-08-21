//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A splendid artistic database, filled with vibrant colors and whimsical creatures

typedef struct Creature {
    char name[50];
    int strength;
    int agility;
    int intelligence;
} Creature;

typedef struct Database {
    Creature creatures[10];
    int numCreatures;
} Database;

void initializeDatabase(Database* db) {
    db->numCreatures = 0;
}

void addCreature(Database* db, const char* name, int strength, int agility, int intelligence) {
    if (db->numCreatures < 10) {
        strcpy(db->creatures[db->numCreatures].name, name);
        db->creatures[db->numCreatures].strength = strength;
        db->creatures[db->numCreatures].agility = agility;
        db->creatures[db->numCreatures].intelligence = intelligence;
        db->numCreatures++;
    } else {
        printf("Database is full!\n");
    }
}

void searchCreatureByName(const Database* db, const char* name) {
    int i;
    for (i = 0; i < db->numCreatures; i++) {
        if (strcmp(db->creatures[i].name, name) == 0) {
            printf("Found creature %s with stats:\n", name);
            printf("Strength: %d\n", db->creatures[i].strength);
            printf("Agility: %d\n", db->creatures[i].agility);
            printf("Intelligence: %d\n", db->creatures[i].intelligence);
            return;
        }
    }
    printf("Creature not found.\n");
}

int main() {
    Database db;
    initializeDatabase(&db);

    addCreature(&db, "Whimsical Puffball", 3, 5, 7);
    addCreature(&db, "Rainbow Snake", 10, 2, 8);
    addCreature(&db, "Laughing Leaf", 4, 6, 9);
    addCreature(&db, "Mystic Turtle", 8, 3, 10);
    addCreature(&db, "Glimmering Goblin", 5, 4, 6);

    searchCreatureByName(&db, "Rainbow Snake");
    searchCreatureByName(&db, "Butterfly"); // Creature not found

    return 0;
}