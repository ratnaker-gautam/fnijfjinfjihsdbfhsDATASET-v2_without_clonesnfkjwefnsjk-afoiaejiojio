//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_ENTRIES 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} entry_t;

typedef struct {
    entry_t entries[MAX_NUM_ENTRIES];
    int num_entries;
} database_t;

void init_database(database_t *db) {
    db->num_entries = 0;
}

bool add_entry(database_t *db, const char *key, const char *value) {
    if (db->num_entries >= MAX_NUM_ENTRIES) {
        return false;
    }

    strncpy(db->entries[db->num_entries].key, key, MAX_KEY_LENGTH);
    strncpy(db->entries[db->num_entries].value, value, MAX_VALUE_LENGTH);

    db->num_entries++;

    return true;
}

bool get_entry(const database_t *db, const char *key, char *value) {
    for (int i = 0; i < db->num_entries; i++) {
        if (strcmp(db->entries[i].key, key) == 0) {
            strncpy(value, db->entries[i].value, MAX_VALUE_LENGTH);
            return true;
        }
    }

    return false;
}

int main() {
    database_t db;
    init_database(&db);

    while (true) {
        printf("Enter command (add/get/exit): ");
        char command[10];
        scanf("%s", command);

        if (strcmp(command, "add") == 0) {
            char key[MAX_KEY_LENGTH];
            char value[MAX_VALUE_LENGTH];

            printf("Enter key: ");
            scanf("%s", key);
            printf("Enter value: ");
            scanf("%s", value);

            add_entry(&db, key, value);
            printf("Entry added.\n");
        } else if (strcmp(command, "get") == 0) {
            char key[MAX_KEY_LENGTH];

            printf("Enter key: ");
            scanf("%s", key);

            char value[MAX_VALUE_LENGTH];
            if (get_entry(&db, key, value)) {
                printf("Value: %s\n", value);
            } else {
                printf("Entry not found.\n");
            }
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}