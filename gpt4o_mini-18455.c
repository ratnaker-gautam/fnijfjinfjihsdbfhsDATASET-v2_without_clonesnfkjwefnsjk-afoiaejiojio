//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50
#define EMAIL_LENGTH 100

typedef struct {
    int id;
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];
} Entry;

void initDatabase(Entry *db) {
    for (int i = 0; i < MAX_ENTRIES; i++) {
        db[i].id = -1; // signify unused entry
    }
}

int addEntry(Entry *db, int count) {
    if (count >= MAX_ENTRIES) {
        printf("Database is full!\n");
        return count;
    }
    
    printf("Adding new entry...\n");
    db[count].id = count;

    printf("Enter name: ");
    scanf("%s", db[count].name);
    
    printf("Enter email: ");
    scanf("%s", db[count].email);
    
    printf("Entry added with ID: %d\n", db[count].id);
    return count + 1;
}

void viewEntries(Entry *db, int count) {
    printf("\nCurrent Database Entries:\n");
    for (int i = 0; i < count; i++) {
        if (db[i].id != -1) {
            printf("ID: %d, Name: %s, Email: %s\n", db[i].id, db[i].name, db[i].email);
        }
    }
}

void deleteEntry(Entry *db, int *count) {
    int id;
    printf("Enter the ID of the entry to delete: ");
    scanf("%d", &id);
    
    if (id < 0 || id >= *count || db[id].id == -1) {
        printf("Entry not found!\n");
        return;
    }

    db[id].id = -1; // Mark as unused
    printf("Entry with ID: %d has been deleted.\n", id);
}

void updateEntry(Entry *db) {
    int id;
    printf("Enter the ID of the entry to update: ");
    scanf("%d", &id);
    
    if (id < 0 || id >= MAX_ENTRIES || db[id].id == -1) {
        printf("Entry not found!\n");
        return;
    }

    printf("Updating entry with ID: %d...\n", id);
    printf("Enter new name: ");
    scanf("%s", db[id].name);
    
    printf("Enter new email: ");
    scanf("%s", db[id].email);
    
    printf("Entry updated!\n");
}

void searchByEmail(Entry *db, int count) {
    char email[EMAIL_LENGTH];
    printf("Enter email to search for: ");
    scanf("%s", email);
    int found = 0;

    printf("Search Results:\n");
    for (int i = 0; i < count; i++) {
        if (db[i].id != -1 && strcmp(db[i].email, email) == 0) {
            printf("ID: %d, Name: %s\n", db[i].id, db[i].name);
            found = 1;
        }
    }

    if (!found) {
        printf("No entries found for email: %s\n", email);
    }
}

int main() {
    Entry database[MAX_ENTRIES];
    initDatabase(database);
    int entryCount = 0;
    int choice;

    while (1) {
        printf("\nDatabase Menu:\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. Update Entry\n");
        printf("4. Delete Entry\n");
        printf("5. Search by Email\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                entryCount = addEntry(database, entryCount);
                break;
            case 2:
                viewEntries(database, entryCount);
                break;
            case 3:
                updateEntry(database);
                break;
            case 4:
                deleteEntry(database, &entryCount);
                break;
            case 5:
                searchByEmail(database, entryCount);
                break;
            case 6:
                printf("Exiting database. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}