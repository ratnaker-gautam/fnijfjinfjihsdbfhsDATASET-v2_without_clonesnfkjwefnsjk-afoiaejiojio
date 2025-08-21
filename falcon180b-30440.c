//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBER_LENGTH 15
#define MAX_ENTRIES 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} entry_t;

void add_entry(entry_t entries[], int num_entries, char* name, char* number) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            strcpy(entries[i].number, number);
            return;
        }
    }
    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].number, number);
    num_entries++;
}

void delete_entry(entry_t entries[], int num_entries, char* name) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            for (int j = i; j < num_entries - 1; j++) {
                strcpy(entries[j].name, entries[j+1].name);
                strcpy(entries[j].number, entries[j+1].number);
            }
            num_entries--;
            return;
        }
    }
}

void search_entry(entry_t entries[], int num_entries, char* name) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Name: %s\nNumber: %s\n", entries[i].name, entries[i].number);
            return;
        }
    }
    printf("Entry not found.\n");
}

void print_entries(entry_t entries[], int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        printf("Name: %s\nNumber: %s\n", entries[i].name, entries[i].number);
    }
}

int main() {
    entry_t entries[MAX_ENTRIES];
    int num_entries = 0;

    add_entry(entries, num_entries, "John Smith", "555-1234");
    add_entry(entries, num_entries, "Jane Doe", "555-5678");

    print_entries(entries, num_entries);

    search_entry(entries, num_entries, "John Smith");

    delete_entry(entries, num_entries, "John Smith");

    print_entries(entries, num_entries);

    return 0;
}