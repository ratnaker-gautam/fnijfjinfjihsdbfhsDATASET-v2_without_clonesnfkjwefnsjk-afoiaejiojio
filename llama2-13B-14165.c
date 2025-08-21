//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define PHONEBOOK_MAX_NAME_LENGTH 50
#define PHONEBOOK_MAX_NUMBER_LENGTH 20
#define PHONEBOOK_MAX_ENTRIES 100

// Structure to store phonebook entries
typedef struct {
    char name[PHONEBOOK_MAX_NAME_LENGTH];
    char number[PHONEBOOK_MAX_NUMBER_LENGTH];
} phonebook_entry_t;

// Function to initialize the phonebook
void phonebook_init(phonebook_entry_t *phonebook, int max_entries) {
    int i;
    for (i = 0; i < max_entries; i++) {
        phonebook[i].name[0] = '\0';
        phonebook[i].number[0] = '\0';
    }
}

// Function to add a new entry to the phonebook
void phonebook_add_entry(phonebook_entry_t *phonebook, const char *name, const char *number) {
    int i;
    for (i = 0; i < PHONEBOOK_MAX_ENTRIES; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            // Entry already exists, update the number
            strcpy(phonebook[i].number, number);
            return;
        }
    }
    // Entry does not exist, add it to the end of the list
    strcpy(phonebook[i].name, name);
    strcpy(phonebook[i].number, number);
    i++;
}

// Function to search for an entry in the phonebook
phonebook_entry_t *phonebook_search(const char *name, phonebook_entry_t *phonebook) {
    int i;
    for (i = 0; i < PHONEBOOK_MAX_ENTRIES; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            return &phonebook[i];
        }
    }
    return NULL;
}

// Function to print all entries in the phonebook
void phonebook_print(phonebook_entry_t *phonebook) {
    int i;
    for (i = 0; i < PHONEBOOK_MAX_ENTRIES; i++) {
        printf("%d: %s %s\n", i, phonebook[i].name, phonebook[i].number);
    }
}

int main() {
    phonebook_entry_t phonebook[PHONEBOOK_MAX_ENTRIES];
    int i;
    srand(time(NULL));

    // Initialize the phonebook
    phonebook_init(phonebook, PHONEBOOK_MAX_ENTRIES);

    // Add some entries to the phonebook
    phonebook_add_entry(phonebook, "John Doe", "555-1234");
    phonebook_add_entry(phonebook, "Jane Doe", "555-5678");
    phonebook_add_entry(phonebook, "Bob Smith", "555-9012");

    // Search for an entry in the phonebook
    phonebook_entry_t *entry = phonebook_search("John Doe", phonebook);
    if (entry != NULL) {
        printf("Found John Doe with number 555-1234\n");
    } else {
        printf("Did not find John Doe in the phonebook\n");
    }

    // Print all entries in the phonebook
    phonebook_print(phonebook);

    return 0;
}