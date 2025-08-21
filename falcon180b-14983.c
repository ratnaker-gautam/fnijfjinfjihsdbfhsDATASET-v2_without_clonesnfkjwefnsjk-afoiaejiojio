//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 100

// Define the data structure for a single entry
typedef struct entry {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} Entry;

// Define the data structure for the database
typedef struct database {
    Entry entries[MAX_ENTRIES];
    int num_entries;
} Database;

// Function to initialize the database
void init_database(Database* db) {
    db->num_entries = 0;
}

// Function to add an entry to the database
void add_entry(Database* db, char* name, char* value) {
    if (db->num_entries >= MAX_ENTRIES) {
        printf("Error: Database is full.\n");
        return;
    }
    strcpy(db->entries[db->num_entries].name, name);
    strcpy(db->entries[db->num_entries].value, value);
    db->num_entries++;
}

// Function to search for an entry in the database
int search_entry(Database* db, char* name) {
    for (int i = 0; i < db->num_entries; i++) {
        if (strcmp(db->entries[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to display all entries in the database
void display_entries(Database* db) {
    for (int i = 0; i < db->num_entries; i++) {
        printf("Name: %s\nValue: %s\n", db->entries[i].name, db->entries[i].value);
    }
}

int main() {
    Database db;
    init_database(&db);

    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];

    while (1) {
        printf("1. Add entry\n2. Search entry\n3. Display all entries\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter name: ");
            scanf("%s", name);
            printf("Enter value: ");
            scanf("%s", value);
            add_entry(&db, name, value);
            break;
        case 2:
            printf("Enter name to search: ");
            scanf("%s", name);
            int index = search_entry(&db, name);
            if (index!= -1) {
                printf("Name: %s\nValue: %s\n", db.entries[index].name, db.entries[index].value);
            } else {
                printf("Entry not found.\n");
            }
            break;
        case 3:
            display_entries(&db);
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}