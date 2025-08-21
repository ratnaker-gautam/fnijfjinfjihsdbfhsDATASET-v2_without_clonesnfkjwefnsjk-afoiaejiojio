//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LENGTH 50
#define MAX_NUMBER_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} entry_t;

void add_entry(entry_t entries[], int num_entries, char* name, char* number) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Phone book is full.\n");
        return;
    }

    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Error: Duplicate entry.\n");
            return;
        }
    }

    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].number, number);
    num_entries++;
}

void delete_entry(entry_t entries[], int num_entries, char* name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            memmove(&entries[i], &entries[i+1], (num_entries - i - 1) * sizeof(entry_t));
            num_entries--;
            return;
        }
    }

    printf("Error: Entry not found.\n");
}

void search_entry(entry_t entries[], int num_entries, char* name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Name: %s\nNumber: %s\n", entries[i].name, entries[i].number);
            return;
        }
    }

    printf("Error: Entry not found.\n");
}

int main() {
    entry_t entries[MAX_ENTRIES];
    int num_entries = 0;

    add_entry(entries, num_entries, "John Doe", "123-4567");
    add_entry(entries, num_entries, "Jane Smith", "987-6543");

    search_entry(entries, num_entries, "John Doe");
    search_entry(entries, num_entries, "Jane Smith");

    delete_entry(entries, num_entries, "Jane Smith");

    search_entry(entries, num_entries, "Jane Smith");

    return 0;
}