//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20
#define MAX_ENTRIES 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *name, char *phone_number);
void search_entry(char *name);
void delete_entry(char *name);
void print_entries();

int main() {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];

    // Add some entries to the phone book
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    // Search for an entry
    search_entry("John Doe");

    // Delete an entry
    delete_entry("Jane Doe");

    // Print all the entries
    print_entries();

    return 0;
}

void add_entry(char *name, char *phone_number) {
    int i;

    // Check if the name is already in the phone book
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Error: %s already in phone book.\n", name);
            return;
        }
    }

    // Check if the phone number is already in use
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].phone_number, phone_number) == 0) {
            printf("Error: %s already in use.\n", phone_number);
            return;
        }
    }

    // Add the entry to the phone book
    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].phone_number, phone_number);
    num_entries++;

    printf("Entry added: %s %s\n", name, phone_number);
}

void search_entry(char *name) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Found: %s %s\n", entries[i].name, entries[i].phone_number);
            return;
        }
    }

    printf("Not found: %s\n", name);
}

void delete_entry(char *name) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            // Remove the entry from the phone book
            memmove(entries + i, entries + i + 1, (num_entries - i - 1) * sizeof(entry_t));
            num_entries--;

            printf("Entry deleted: %s\n", name);
            return;
        }
    }

    printf("Error: %s not found in phone book.\n", name);
}

void print_entries() {
    int i;

    for (i = 0; i < num_entries; i++) {
        printf("%d: %s %s\n", i, entries[i].name, entries[i].phone_number);
    }
}