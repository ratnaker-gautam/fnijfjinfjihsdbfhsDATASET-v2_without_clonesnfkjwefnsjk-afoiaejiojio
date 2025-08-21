//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_KEYS 100
#define MAX_NUM_VALUES 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} key_value_pair;

typedef struct {
    int num_keys;
    int num_values;
    key_value_pair keys_values[MAX_NUM_KEYS][MAX_NUM_VALUES];
} database;

void create_database(database *db) {
    db->num_keys = 0;
    db->num_values = 0;
}

void add_key_value_pair(database *db, char *key, char *value) {
    if (db->num_keys >= MAX_NUM_KEYS || db->num_values >= MAX_NUM_VALUES) {
        printf("Error: Maximum number of keys or values reached.\n");
        return;
    }

    int key_index = db->num_keys;
    int value_index = db->num_values;

    strcpy(db->keys_values[key_index][value_index].key, key);
    strcpy(db->keys_values[key_index][value_index].value, value);

    db->num_keys++;
    db->num_values++;
}

void display_database(database *db) {
    for (int i = 0; i < db->num_keys; i++) {
        printf("Key %d: %s\n", i, db->keys_values[i][0].key);
        for (int j = 0; j < db->num_values; j++) {
            printf("\tValue %d: %s\n", j, db->keys_values[i][j].value);
        }
    }
}

int main() {
    database db;
    create_database(&db);

    add_key_value_pair(&db, "Name", "John Doe");
    add_key_value_pair(&db, "Age", "25");
    add_key_value_pair(&db, "City", "New York");

    display_database(&db);

    return 0;
}