//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 50

typedef struct {
    char name[MAX_ENTRY_LENGTH];
    int age;
} entry_t;

entry_t entries[MAX_ENTRIES];

int num_entries = 0;

void add_entry(char* name, int age) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: database is full\n");
        return;
    }

    strcpy(entries[num_entries].name, name);
    entries[num_entries].age = age;

    num_entries++;
}

void search_entry(char* name) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Name: %s\nAge: %d\n", entries[i].name, entries[i].age);
            return;
        }
    }

    printf("Entry not found\n");
}

int main() {
    add_entry("John", 25);
    add_entry("Jane", 30);
    add_entry("Bob", 40);

    search_entry("John");
    search_entry("Jane");
    search_entry("Bob");

    search_entry("Alice");

    return 0;
}