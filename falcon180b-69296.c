//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} entry_t;

typedef struct {
    int num_entries;
    entry_t entries[MAX_ENTRIES];
} database_t;

void add_entry(database_t* db, char* name, char* value) {
    if (db->num_entries >= MAX_ENTRIES) {
        printf("Error: Database is full.\n");
        return;
    }

    int i;
    for (i = 0; i < db->num_entries; i++) {
        if (strcmp(db->entries[i].name, name) == 0) {
            printf("Error: Entry with name '%s' already exists.\n", name);
            return;
        }
    }

    strcpy(db->entries[db->num_entries].name, name);
    strcpy(db->entries[db->num_entries].value, value);
    db->num_entries++;
}

void delete_entry(database_t* db, char* name) {
    int i;
    for (i = 0; i < db->num_entries; i++) {
        if (strcmp(db->entries[i].name, name) == 0) {
            memmove(&db->entries[i], &db->entries[i+1], sizeof(entry_t) * (db->num_entries - i - 1));
            db->num_entries--;
            return;
        }
    }

    printf("Error: Entry with name '%s' not found.\n", name);
}

void print_entries(database_t* db) {
    printf("Name\tValue\n");
    int i;
    for (i = 0; i < db->num_entries; i++) {
        printf("%s\t%s\n", db->entries[i].name, db->entries[i].value);
    }
}

int main() {
    database_t db;
    db.num_entries = 0;

    add_entry(&db, "John", "25");
    add_entry(&db, "Jane", "30");

    print_entries(&db);

    delete_entry(&db, "John");

    print_entries(&db);

    return 0;
}