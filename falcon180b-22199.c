//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

Entry database[MAX_ENTRIES];
int num_entries;

int compare_entries(const void* a, const void* b) {
    const Entry* entry_a = (const Entry*)a;
    const Entry* entry_b = (const Entry*)b;
    return strcmp(entry_a->key, entry_b->key);
}

void add_entry(char* key, char* value) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: database is full\n");
        return;
    }
    strcpy(database[num_entries].key, key);
    strcpy(database[num_entries].value, value);
    num_entries++;
}

void search_entries(char* key) {
    qsort(database, num_entries, sizeof(Entry), compare_entries);
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(database[i].key, key) == 0) {
            printf("%s: %s\n", key, database[i].value);
        }
    }
}

int main() {
    num_entries = 0;
    add_entry("name", "John Doe");
    add_entry("age", "30");
    add_entry("city", "New York");
    search_entries("name");
    search_entries("age");
    search_entries("city");
    return 0;
}