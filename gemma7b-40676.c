//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 10

typedef struct Entry {
    char name[20];
    char number[20];
} Entry;

Entry entries[MAX_ENTRIES];

void addEntry(char *name, char *number) {
    Entry newEntry;
    strcpy(newEntry.name, name);
    strcpy(newEntry.number, number);

    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (entries[i].name == NULL) {
            entries[i] = newEntry;
            return;
        }
    }

    printf("Error: Phone book is full.\n");
}

void searchEntry(char *name) {
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Name: %s\n", entries[i].name);
            printf("Number: %s\n", entries[i].number);
            return;
        }
    }

    printf("Error: No entry found for that name.\n");
}

int main() {
    addEntry("John Doe", "123-456-7890");
    addEntry("Jane Doe", "456-789-0123");
    addEntry("Peter Pan", "555-246-8012");

    searchEntry("John Doe");
    searchEntry("Jane Doe");
    searchEntry("Mary Poppins");

    return 0;
}