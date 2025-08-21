//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

Entry database[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* key, char* value) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Database is full\n");
        return;
    }

    strncpy(database[num_entries].key, key, MAX_KEY_LENGTH);
    strncpy(database[num_entries].value, value, MAX_VALUE_LENGTH);

    num_entries++;
}

int search_key(char* key) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(database[i].key, key) == 0) {
            printf("Value: %s\n", database[i].value);
            return 1;
        }
    }

    printf("Key not found\n");
    return 0;
}

int main() {
    add_entry("Name", "John");
    add_entry("Age", "30");
    add_entry("City", "New York");

    search_key("Name");
    search_key("Address");

    return 0;
}