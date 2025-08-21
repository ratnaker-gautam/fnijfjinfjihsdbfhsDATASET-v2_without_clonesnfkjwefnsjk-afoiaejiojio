//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARACTERS 50
#define NAME_LENGTH 100
#define RELATIONSHIP_LENGTH 200

typedef struct Character {
    char name[NAME_LENGTH];
    char relationship[RELATIONSHIP_LENGTH];
} Character;

typedef struct Database {
    Character characters[MAX_CHARACTERS];
    int count;
} Database;

// Function prototypes
void initializeDatabase(Database *db);
void addCharacter(Database *db, const char *name, const char *relationship);
void displayCharacters(const Database *db);
int indexSearch(const Database *db, const char *name);

int main() {
    Database db;
    initializeDatabase(&db);

    // Adding characters as Romeo, Juliet, and their relationships
    addCharacter(&db, "Romeo Montague", "In love with Juliet Capulet");
    addCharacter(&db, "Juliet Capulet", "In love with Romeo Montague");
    addCharacter(&db, "Mercutio", "Friend of Romeo");
    addCharacter(&db, "Tybalt Capulet", "Cousin of Juliet, enemy of Romeo");
    addCharacter(&db, "Benvolio", "Cousin of Romeo");

    printf("Character Database: \n");
    displayCharacters(&db);

    // Searching for characters
    char searchName[NAME_LENGTH];
    printf("\nEnter a character name to search for their relationship: ");
    fgets(searchName, NAME_LENGTH, stdin);
    searchName[strcspn(searchName, "\n")] = 0; // Remove newline character

    int index = indexSearch(&db, searchName);
    if (index != -1) {
        printf("Found: %s - %s\n", db.characters[index].name, db.characters[index].relationship);
    } else {
        printf("Character not found in the database.\n");
    }

    return 0;
}

void initializeDatabase(Database *db) {
    db->count = 0;
}

void addCharacter(Database *db, const char *name, const char *relationship) {
    if (db->count < MAX_CHARACTERS) {
        strncpy(db->characters[db->count].name, name, NAME_LENGTH);
        strncpy(db->characters[db->count].relationship, relationship, RELATIONSHIP_LENGTH);
        db->count++;
    } else {
        printf("No more space to add characters!\n");
    }
}

void displayCharacters(const Database *db) {
    for (int i = 0; i < db->count; i++) {
        printf("Character %d: %s - %s\n", i+1, db->characters[i].name, db->characters[i].relationship);
    }
}

int indexSearch(const Database *db, const char *name) {
    for (int i = 0; i < db->count; i++) {
        if (strcasecmp(db->characters[i].name, name) == 0) {
            return i;
        }
    }
    return -1; // Character not found
}