//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SURREAL_MAX_TABLE_SIZE 64
#define SURREAL_MAX_KEY_SIZE 32
#define SURREAL_MAX_VALUE_SIZE 128

typedef struct {
    char key[SURREAL_MAX_KEY_SIZE];
    char value[SURREAL_MAX_VALUE_SIZE];
} surreal_db_entry_t;

typedef struct {
    surreal_db_entry_t entries[SURREAL_MAX_TABLE_SIZE];
    int num_entries;
} surreal_db_table_t;

int surreal_db_init(surreal_db_table_t *table) {
    memset(table, 0, sizeof(surreal_db_table_t));
    return 0;
}

int surreal_db_insert(surreal_db_table_t *table, char *key, char *value) {
    if (table->num_entries >= SURREAL_MAX_TABLE_SIZE) {
        return -1;
    }

    strcpy(table->entries[table->num_entries].key, key);
    strcpy(table->entries[table->num_entries].value, value);
    table->num_entries++;

    return 0;
}

int surreal_db_get(surreal_db_table_t *table, char *key, char *value) {
    for (int i = 0; i < table->num_entries; i++) {
        if (strcmp(table->entries[i].key, key) == 0) {
            strcpy(value, table->entries[i].value);
            return 0;
        }
    }

    return -1;
}

int main() {
    surreal_db_table_t table;
    surreal_db_init(&table);

    surreal_db_insert(&table, "Alice", "In Wonderland");
    surreal_db_insert(&table, "Bob", "In The Matrix");
    surreal_db_insert(&table, "Carol", "In The Twilight Zone");

    char value[SURREAL_MAX_VALUE_SIZE];
    surreal_db_get(&table, "Alice", value);
    printf("%s is %s\n", "Alice", value);

    surreal_db_get(&table, "Bob", value);
    printf("%s is %s\n", "Bob", value);

    surreal_db_get(&table, "Carol", value);
    printf("%s is %s\n", "Carol", value);

    return 0;
}