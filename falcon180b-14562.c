//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_NUM_KEYS 1000

// Structure to hold key-value pairs
typedef struct {
    char key[MAX_KEY_LENGTH];
    int value;
} KeyValuePair;

// Structure to hold a database table
typedef struct {
    int num_keys;
    KeyValuePair keys[MAX_NUM_KEYS];
} DatabaseTable;

// Function to initialize a database table
void init_table(DatabaseTable *table) {
    table->num_keys = 0;
}

// Function to add a key-value pair to a database table
void add_key_value(DatabaseTable *table, char *key, int value) {
    if (table->num_keys >= MAX_NUM_KEYS) {
        printf("Error: Table is full.\n");
        return;
    }

    strcpy(table->keys[table->num_keys].key, key);
    table->keys[table->num_keys].value = value;
    table->num_keys++;
}

// Function to search for a key in a database table
int search_key(DatabaseTable *table, char *key) {
    int i;
    for (i = 0; i < table->num_keys; i++) {
        if (strcmp(table->keys[i].key, key) == 0) {
            return table->keys[i].value;
        }
    }
    return -1;
}

// Function to print a database table
void print_table(DatabaseTable *table) {
    int i;
    printf("Table:\n");
    for (i = 0; i < table->num_keys; i++) {
        printf("%s: %d\n", table->keys[i].key, table->keys[i].value);
    }
}

int main() {
    DatabaseTable table;
    init_table(&table);

    add_key_value(&table, "name", "John");
    add_key_value(&table, "age", 30);
    add_key_value(&table, "city", "New York");

    print_table(&table);

    int age = search_key(&table, "age");
    printf("Age: %d\n", age);

    return 0;
}