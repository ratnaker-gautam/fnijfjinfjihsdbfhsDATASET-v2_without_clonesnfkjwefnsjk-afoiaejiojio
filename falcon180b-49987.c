//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Dennis Ritchie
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

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *name, char *value) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strncpy(entries[num_entries].name, name, MAX_NAME_LEN);
    strncpy(entries[num_entries].value, value, MAX_VALUE_LEN);
    num_entries++;
}

void display_entries() {
    printf("Name\tValue\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\n", entries[i].name, entries[i].value);
    }
}

void search_entry(char *name) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Value: %s\n", entries[i].value);
            return;
        }
    }
    printf("Entry not found.\n");
}

int main() {
    add_entry("John", "25");
    add_entry("Jane", "30");
    add_entry("Bob", "40");

    display_entries();

    search_entry("John");
    search_entry("Dave");

    return 0;
}