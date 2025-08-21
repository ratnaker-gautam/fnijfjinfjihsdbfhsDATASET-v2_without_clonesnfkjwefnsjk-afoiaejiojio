//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LENGTH 100
#define MAX_NUMBER_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} entry_t;

entry_t phonebook[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *name, char *number) {
    strncpy(phonebook[num_entries].name, name, MAX_NAME_LENGTH);
    strncpy(phonebook[num_entries].number, number, MAX_NUMBER_LENGTH);
    num_entries++;
}

void print_entries() {
    printf("Name\tNumber\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\n", phonebook[i].name, phonebook[i].number);
    }
}

void search_entry(char *name) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            printf("Number for %s: %s\n", name, phonebook[i].number);
            return;
        }
    }
    printf("No entry found for %s.\n", name);
}

int main() {
    add_entry("Alice", "555-1234");
    add_entry("Bob", "555-5678");
    add_entry("Charlie", "555-9012");
    add_entry("David", "555-3456");

    print_entries();

    search_entry("Alice");
    search_entry("Eve");

    return 0;
}