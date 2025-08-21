//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_STRING_LENGTH 100

typedef struct {
    char name[MAX_STRING_LENGTH];
    char location[MAX_STRING_LENGTH];
    int type;  // E.g., 0: Food, 1: Water, 2: Fuel, 3: Weapons
} VaultItem;

typedef struct {
    VaultItem items[MAX_ENTRIES];
    int count;
} Database;

void initDatabase(Database *db) {
    db->count = 0;
}

void addItem(Database *db, const char *name, const char *location, int type) {
    if (db->count < MAX_ENTRIES) {
        strncpy(db->items[db->count].name, name, MAX_STRING_LENGTH);
        strncpy(db->items[db->count].location, location, MAX_STRING_LENGTH);
        db->items[db->count].type = type;
        db->count++;
    } else {
        printf("Database is full! Cannot add more items.\n");
    }
}

void searchItemByName(Database *db, const char *name) {
    printf("Searching for item: %s\n", name);
    for (int i = 0; i < db->count; i++) {
        if (strncmp(db->items[i].name, name, MAX_STRING_LENGTH) == 0) {
            printf("Found: %s, Location: %s, Type: %d\n", 
                   db->items[i].name, db->items[i].location, db->items[i].type);
            return;
        }
    }
    printf("Item not found!\n");
}

void displayAllItems(Database *db) {
    printf("Listing all items in the database:\n");
    for (int i = 0; i < db->count; i++) {
        printf("%d: %s, Location: %s, Type: %d\n", 
               i+1, db->items[i].name, db->items[i].location, db->items[i].type);
    }
}

void saveDatabase(Database *db, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Unable to open file for writing");
        return;
    }
    for (int i = 0; i < db->count; i++) {
        fprintf(file, "%s;%s;%d\n", db->items[i].name, db->items[i].location, db->items[i].type);
    }
    fclose(file);
    printf("Database saved to %s\n", filename);
}

void loadDatabase(Database *db, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file for reading");
        return;
    }
    char line[256];
    while (fgets(line, sizeof(line), file) && db->count < MAX_ENTRIES) {
        char name[MAX_STRING_LENGTH];
        char location[MAX_STRING_LENGTH];
        int type;
        sscanf(line, "%[^;];%[^;];%d", name, location, &type);
        addItem(db, name, location, type);
    }
    fclose(file);
    printf("Database loaded from %s\n", filename);
}

void cleanupDatabase(Database *db) {
    db->count = 0;  // Keep only the item count reset
    printf("Database cleaned up.\n");
}

int main() {
    Database db;
    initDatabase(&db);

    addItem(&db, "Canned Beans", "Old Grocery Store", 0);
    addItem(&db, "Bottled Water", "Water Filtration Plant", 1);
    addItem(&db, "Gasoline", "Abandoned Gas Station", 2);
    addItem(&db, "Hunting Rifle", "Ruined Police Station", 3);

    displayAllItems(&db);

    searchItemByName(&db, "Bottled Water");
    searchItemByName(&db, "Chocolate");

    saveDatabase(&db, "survival_database.txt");
    cleanupDatabase(&db);

    loadDatabase(&db, "survival_database.txt");
    displayAllItems(&db);

    return 0;
}