//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
    int index;
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* name, char* value) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    int i = 0;
    while (i < num_entries && strcmp(entries[i].name, name)!= 0) {
        i++;
    }

    if (i == num_entries) {
        strcpy(entries[i].name, name);
        strcpy(entries[i].value, value);
        entries[i].index = num_entries;
        num_entries++;
    } else {
        strcpy(entries[i].value, value);
    }
}

void search_entry(char* name) {
    int i = 0;
    while (i < num_entries && strcmp(entries[i].name, name)!= 0) {
        i++;
    }

    if (i == num_entries) {
        printf("Entry not found.\n");
    } else {
        printf("Value: %s\n", entries[i].value);
    }
}

void main() {
    printf("Cyberpunk Database Indexing System\n");

    add_entry("Johnny Silverhand", "Lead singer of Samurai");
    add_entry("V", "Mercenary and protagonist of Cyberpunk 2077");
    add_entry("Night City", "Futuristic metropolis in California");

    search_entry("Johnny Silverhand");
    search_entry("Arasaka");

    return 0;
}