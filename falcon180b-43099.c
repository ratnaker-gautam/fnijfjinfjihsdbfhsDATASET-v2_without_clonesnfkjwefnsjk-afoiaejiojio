//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LEN 50
#define MAX_NUMBER_LEN 15

typedef struct {
    char name[MAX_NAME_LEN];
    char number[MAX_NUMBER_LEN];
} Entry;

void add_entry(Entry* entries, int num_entries, char* name, char* number) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Phone book is full\n");
        return;
    }

    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].number, number);

    num_entries++;
}

void view_entries(Entry* entries, int num_entries) {
    printf("Phone book entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", entries[i].name, entries[i].number);
    }
}

void search_entry(Entry* entries, int num_entries, char* name) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Found entry:\n");
            printf("Name: %s\n", entries[i].name);
            printf("Number: %s\n", entries[i].number);
            return;
        }
    }

    printf("Entry not found\n");
}

int main() {
    Entry entries[MAX_ENTRIES];
    int num_entries = 0;

    add_entry(entries, num_entries, "John Doe", "555-1234");
    add_entry(entries, num_entries, "Jane Smith", "555-5678");

    view_entries(entries, num_entries);

    search_entry(entries, num_entries, "John Doe");

    return 0;
}