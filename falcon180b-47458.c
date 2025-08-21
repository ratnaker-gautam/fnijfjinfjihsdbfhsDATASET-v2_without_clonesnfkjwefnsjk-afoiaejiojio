//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LENGTH 50
#define MAX_NUMBER_LENGTH 20

// Struct to represent a phone book entry
typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} entry_t;

// Function to add a new entry to the phone book
void add_entry(entry_t *phone_book, int num_entries, char *name, char *number) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Phone book is full!\n");
        return;
    }

    // Copy name and number to new entry
    strcpy(phone_book[num_entries].name, name);
    strcpy(phone_book[num_entries].number, number);

    // Increment number of entries
    num_entries++;
}

// Function to search for an entry in the phone book
int search_entry(entry_t *phone_book, int num_entries, char *name) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Found entry for %s: %s\n", name, phone_book[i].number);
            return i;
        }
    }

    printf("Entry not found.\n");
    return -1;
}

// Function to delete an entry from the phone book
void delete_entry(entry_t *phone_book, int num_entries, int index) {
    int i;

    // Shift entries after the deleted entry up by one
    for (i = index; i < num_entries - 1; i++) {
        strcpy(phone_book[i].name, phone_book[i + 1].name);
        strcpy(phone_book[i].number, phone_book[i + 1].number);
    }

    // Decrement number of entries
    num_entries--;
}

int main() {
    entry_t phone_book[MAX_ENTRIES];
    int num_entries = 0;

    // Initialize phone book with some entries
    add_entry(phone_book, num_entries, "John Doe", "555-1234");
    add_entry(phone_book, num_entries, "Jane Smith", "555-5678");

    // Search for an entry
    int index = search_entry(phone_book, num_entries, "John Doe");
    if (index!= -1) {
        delete_entry(phone_book, num_entries, index);
    }

    // Print remaining entries
    printf("Remaining entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("Name: %s, Number: %s\n", phone_book[i].name, phone_book[i].number);
    }

    return 0;
}