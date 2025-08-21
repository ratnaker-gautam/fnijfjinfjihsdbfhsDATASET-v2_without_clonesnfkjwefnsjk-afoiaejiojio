//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_PHONE_LEN 20
#define MAX_ENTRIES 100

// Structure to store phone book entries
typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
} entry_t;

// Array to store phone book entries
entry_t entries[MAX_ENTRIES];
int num_entries = 0;

// Function to add a new entry to the phone book
void add_entry(char *name, char *phone) {
    if (num_entries == MAX_ENTRIES) {
        printf("Phone book is full. Unable to add new entry.\n");
        return;
    }

    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].phone, phone);
    num_entries++;
}

// Function to search for a specific entry in the phone book
entry_t *search_entry(char *name) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            return &entries[i];
        }
    }

    return NULL;
}

// Function to delete an entry from the phone book
void delete_entry(char *name) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            // Found the entry to delete
            memmove(&entries[i], &entries[i+1], (num_entries - i - 1) * sizeof(entry_t));
            num_entries--;
            break;
        }
    }
}

int main() {
    // Example usage of the phone book
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    // Search for an entry
    entry_t *found_entry = search_entry("John Doe");
    if (found_entry != NULL) {
        printf("Found entry for John Doe with phone number 555-1234.\n");
    } else {
        printf("No entry found for John Doe.\n");
    }

    // Delete an entry
    delete_entry("Jane Doe");

    // Print the updated phone book
    for (int i = 0; i < num_entries; i++) {
        printf("%d: %s %s\n", i, entries[i].name, entries[i].phone);
    }

    return 0;
}