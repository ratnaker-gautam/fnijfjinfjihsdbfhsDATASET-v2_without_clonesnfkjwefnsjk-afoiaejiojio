//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LENGTH 50
#define MAX_INDEX_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char index[MAX_INDEX_LENGTH];
    int id;
} CyberDatabaseEntry;

typedef struct {
    CyberDatabaseEntry entries[MAX_ENTRIES];
    int count;
} CyberDatabase;

void initializeDatabase(CyberDatabase *db) {
    db->count = 0;

    // Populate some initial entries for the Cyber City
    strcpy(db->entries[0].name, "Neon Alley");
    strcpy(db->entries[0].index, "NE01");
    db->entries[0].id = 1;

    strcpy(db->entries[1].name, "Hacker's Haven");
    strcpy(db->entries[1].index, "HA02");
    db->entries[1].id = 2;

    strcpy(db->entries[2].name, "Cybernetic Corner");
    strcpy(db->entries[2].index, "CC03");
    db->entries[2].id = 3;

    db->count = 3; // Initially populated with 3 entries
}

void addEntry(CyberDatabase *db, const char *name, const char *index) {
    if (db->count >= MAX_ENTRIES) {
        printf("Database is full! Cannot add more entries.\n");
        return;
    }
    strcpy(db->entries[db->count].name, name);
    strcpy(db->entries[db->count].index, index);
    db->entries[db->count].id = db->count + 1; // Simple ID generation
    db->count++;
    printf("New entry added: %s [%s]\n", name, index);
}

void searchEntryByIndex(CyberDatabase *db, const char *index) {
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->entries[i].index, index) == 0) {
            printf("Found entry: %s with Index: %s (ID: %d)\n", 
                   db->entries[i].name, db->entries[i].index, db->entries[i].id);
            return;
        }
    }
    printf("Entry with index `%s` not found in the database.\n", index);
}

void displayAllEntries(CyberDatabase *db) {
    printf("Listing all cyber entries in the neon-lit database:\n");
    for (int i = 0; i < db->count; i++) {
        printf("Entry ID: %d - Name: %s, Index: %s\n",
               db->entries[i].id,
               db->entries[i].name,
               db->entries[i].index);
    }
}

void deleteEntryByIndex(CyberDatabase *db, const char *index) {
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->entries[i].index, index) == 0) {
            // Shift entries down to remove the current entry
            for (int j = i; j < db->count - 1; j++) {
                db->entries[j] = db->entries[j + 1];
            }
            db->count--;
            printf("Deleted entry with Index: %s\n", index);
            return;
        }
    }
    printf("Entry with index `%s` not found for deletion.\n", index);
}

int main() {
    CyberDatabase db;
    initializeDatabase(&db);

    int choice;
    char name[MAX_NAME_LENGTH];
    char index[MAX_INDEX_LENGTH];

    while (1) {
        printf("\n=====================\n");
        printf(" Cyberpunk Database \n");
        printf("=====================\n");
        printf("1. Add Entry\n");
        printf("2. Search Entry by Index\n");
        printf("3. Display All Entries\n");
        printf("4. Delete Entry by Index\n");
        printf("5. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // Clear newline character from input buffer

        switch (choice) {
            case 1:
                printf("Enter the name of the neon-lit street: ");
                fgets(name, MAX_NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove trailing newline
                printf("Enter the index: ");
                fgets(index, MAX_INDEX_LENGTH, stdin);
                index[strcspn(index, "\n")] = 0; // Remove trailing newline
                addEntry(&db, name, index);
                break;
            case 2:
                printf("Enter the index to search: ");
                fgets(index, MAX_INDEX_LENGTH, stdin);
                index[strcspn(index, "\n")] = 0; // Remove trailing newline
                searchEntryByIndex(&db, index);
                break;
            case 3:
                displayAllEntries(&db);
                break;
            case 4:
                printf("Enter the index to delete: ");
                fgets(index, MAX_INDEX_LENGTH, stdin);
                index[strcspn(index, "\n")] = 0; // Remove trailing newline
                deleteEntryByIndex(&db, index);
                break;
            case 5:
                printf("Shutting down...\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}