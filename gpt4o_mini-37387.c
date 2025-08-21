//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} DatabaseEntry;

typedef struct {
    DatabaseEntry entries[MAX_ENTRIES];
    int size;
} Database;

void initializeDatabase(Database *db) {
    db->size = 0;
}

int insertEntry(Database *db, const char *key, const char *value) {
    if (db->size >= MAX_ENTRIES) {
        printf("Database is full, cannot insert new entry.\n");
        return -1;
    }
    strcpy(db->entries[db->size].key, key);
    strcpy(db->entries[db->size].value, value);
    db->size++;
    return 0;
}

const char* searchEntry(Database *db, const char *key) {
    for (int i = 0; i < db->size; i++) {
        if (strcmp(db->entries[i].key, key) == 0) {
            return db->entries[i].value;
        }
    }
    return NULL;
}

void displayDatabase(Database *db) {
    printf("Database Entries:\n");
    for (int i = 0; i < db->size; i++) {
        printf("Key: %s, Value: %s\n", db->entries[i].key, db->entries[i].value);
    }
}

int main() {
    Database myDatabase;
    initializeDatabase(&myDatabase);

    int choice;
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];

    do {
        printf("\nDatabase Menu:\n");
        printf("1. Insert Entry\n");
        printf("2. Search Entry\n");
        printf("3. Display Database\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline character leftover by scanf

        switch (choice) {
            case 1:
                printf("Enter key: ");
                fgets(key, MAX_KEY_LENGTH, stdin);
                key[strcspn(key, "\n")] = 0; // Remove newline character
                printf("Enter value: ");
                fgets(value, MAX_VALUE_LENGTH, stdin);
                value[strcspn(value, "\n")] = 0; // Remove newline character
                insertEntry(&myDatabase, key, value);
                break;
            case 2:
                printf("Enter key to search: ");
                fgets(key, MAX_KEY_LENGTH, stdin);
                key[strcspn(key, "\n")] = 0; // Remove newline character
                const char* result = searchEntry(&myDatabase, key);
                if (result) {
                    printf("Value: %s\n", result);
                } else {
                    printf("Key not found.\n");
                }
                break;
            case 3:
                displayDatabase(&myDatabase);
                break;
            case 4:
                printf("Exiting.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}