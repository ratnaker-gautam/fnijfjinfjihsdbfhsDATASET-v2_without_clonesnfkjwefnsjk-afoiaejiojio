//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: configurable
// PhoneBook.c - A configurable phone book program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 20
#define MAX_ENTRIES 100

// Structure to store phone book entries
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} entry_t;

// Function to add an entry to the phone book
void add_entry(entry_t *entries, int num_entries, char *name, char *phone_number) {
    int i;

    // Find an empty slot in the array
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, "") == 0) {
            break;
        }
    }

    // If no empty slot found, reallocate the array
    if (i == num_entries) {
        entry_t *new_entries = realloc(entries, (num_entries + 1) * sizeof(entry_t));
        if (new_entries == NULL) {
            perror("Reallocation failed");
            exit(1);
        }
        entries = new_entries;
        num_entries++;
    }

    // Add the new entry to the array
    strcpy(entries[i].name, name);
    strcpy(entries[i].phone_number, phone_number);
}

// Function to remove an entry from the phone book
void remove_entry(entry_t *entries, int num_entries, char *name) {
    int i;

    // Find the index of the entry to be removed
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            break;
        }
    }

    // If the entry is found, remove it from the array
    if (i != num_entries) {
        memmove(&entries[i], &entries[i + 1], (num_entries - i - 1) * sizeof(entry_t));
        num_entries--;
    }
}

// Function to search for an entry in the phone book
int search_entry(entry_t *entries, int num_entries, char *name) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to print the phone book
void print_phone_book(entry_t *entries, int num_entries) {
    int i;

    for (i = 0; i < num_entries; i++) {
        printf("%d: %s %s\n", i, entries[i].name, entries[i].phone_number);
    }
}

int main() {
    entry_t entries[MAX_ENTRIES];
    int num_entries = 0;

    // Add some sample entries to the phone book
    add_entry(entries, MAX_ENTRIES, "John Doe", "555-1234");
    add_entry(entries, MAX_ENTRIES, "Jane Doe", "555-5678");
    add_entry(entries, MAX_ENTRIES, "Bob Smith", "555-9012");

    // Remove an entry from the phone book
    remove_entry(entries, num_entries, "Jane Doe");

    // Search for an entry in the phone book
    int index = search_entry(entries, num_entries, "John Doe");
    if (index != -1) {
        printf("Found John Doe at index %d\n", index);
    } else {
        printf("Did not find John Doe\n");
    }

    // Print the phone book
    print_phone_book(entries, num_entries);

    return 0;
}