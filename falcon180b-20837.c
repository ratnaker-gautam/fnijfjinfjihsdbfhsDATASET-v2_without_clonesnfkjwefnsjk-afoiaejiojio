//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    int index;
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* key, char* value) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return;
    }

    int i = 0;
    while (entries[i].index!= -1 && strcmp(entries[i].key, key)!= 0) {
        i++;
    }

    if (entries[i].index!= -1) {
        printf("Error: duplicate key found.\n");
        return;
    }

    strcpy(entries[i].key, key);
    strcpy(entries[i].value, value);
    entries[i].index = num_entries;
    num_entries++;
}

void remove_entry(char* key) {
    int i = 0;
    while (entries[i].index!= -1 && strcmp(entries[i].key, key)!= 0) {
        i++;
    }

    if (entries[i].index == -1) {
        printf("Error: key not found.\n");
        return;
    }

    entries[i].index = -1;
}

void search_entry(char* key) {
    int i = 0;
    while (entries[i].index!= -1 && strcmp(entries[i].key, key)!= 0) {
        i++;
    }

    if (entries[i].index == -1) {
        printf("Key not found.\n");
        return;
    }

    printf("Key: %s\n", entries[i].key);
    printf("Value: %s\n", entries[i].value);
}

void print_entries() {
    printf("Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        if (entries[i].index!= -1) {
            printf("Key: %s\n", entries[i].key);
            printf("Value: %s\n", entries[i].value);
        }
    }
}

int main() {
    add_entry("name", "John Doe");
    add_entry("age", "30");
    add_entry("gender", "Male");

    print_entries();

    search_entry("name");
    search_entry("address");

    remove_entry("age");

    print_entries();

    return 0;
}