//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000

typedef struct entry {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* key, char* value) {
    if (num_entries == MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strncpy(entries[num_entries].key, key, MAX_KEY_LENGTH);
    strncpy(entries[num_entries].value, value, MAX_VALUE_LENGTH);

    num_entries++;
}

void search_entry(char* key) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].key, key) == 0) {
            printf("Value for key '%s': %s\n", key, entries[i].value);
            return;
        }
    }

    printf("No entry found for key '%s'.\n", key);
}

int main() {
    add_entry("name", "John");
    add_entry("age", "30");
    add_entry("city", "New York");

    search_entry("name");
    search_entry("address");

    return 0;
}