//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LENGTH 30
#define MAX_NUMBER_LENGTH 15

struct entry {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
};

void add_entry(struct entry entries[], int num_entries, char* name, char* number) {
    if (num_entries == MAX_ENTRIES) {
        printf("Phone book is full!\n");
        return;
    }

    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Entry already exists!\n");
            return;
        }
    }

    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].number, number);
    num_entries++;
}

void search_entry(struct entry entries[], int num_entries, char* name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Name: %s\nNumber: %s\n", entries[i].name, entries[i].number);
            return;
        }
    }

    printf("Entry not found!\n");
}

void delete_entry(struct entry entries[], int num_entries, char* name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            memmove(&entries[i], &entries[i+1], sizeof(struct entry) * (num_entries - i - 1));
            num_entries--;
            return;
        }
    }

    printf("Entry not found!\n");
}

int main() {
    struct entry entries[MAX_ENTRIES];
    int num_entries = 0;

    add_entry(entries, num_entries, "Alice", "1234567890");
    add_entry(entries, num_entries, "Bob", "0987654321");

    search_entry(entries, num_entries, "Alice");

    delete_entry(entries, num_entries, "Alice");

    return 0;
}