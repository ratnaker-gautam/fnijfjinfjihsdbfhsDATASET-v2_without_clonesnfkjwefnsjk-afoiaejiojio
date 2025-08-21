//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_KEY_LEN 31
#define MAX_VALUE_LEN 100

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* key, char* value) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached\n");
        return;
    }

    strncpy(entries[num_entries].key, key, MAX_KEY_LEN);
    strncpy(entries[num_entries].value, value, MAX_VALUE_LEN);

    num_entries++;
}

void print_entries() {
    printf("Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s: %s\n", entries[i].key, entries[i].value);
    }
}

void search_entries(char* key) {
    for (int i = 0; i < num_entries; i++) {
        if (strncmp(entries[i].key, key, MAX_KEY_LEN) == 0) {
            printf("%s: %s\n", entries[i].key, entries[i].value);
        }
    }
}

int main() {
    add_entry("name", "John");
    add_entry("age", "30");
    add_entry("city", "New York");

    print_entries();

    search_entries("age");

    return 0;
}