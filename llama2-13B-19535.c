//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20
#define MAX_ENTRIES 100

// Structure to hold a single entry in the phone book
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} entry_t;

// Array to store the phone book entries
entry_t phone_book[MAX_ENTRIES];

// Function to add an entry to the phone book
void add_entry(char *name, char *phone_number) {
    int i;

    // Find an empty slot in the phone book
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (phone_book[i].name[0] == '\0') {
            break;
        }
    }

    // If no empty slot found, return an error message
    if (i == MAX_ENTRIES) {
        printf("Error: Phone book is full.\n");
        return;
    }

    // Copy the name and phone number to the slot
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone_number, phone_number);
}

// Function to retrieve an entry from the phone book
char *get_entry(char *name) {
    int i;

    // Search for the name in the phone book
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(name, phone_book[i].name) == 0) {
            return phone_book[i].phone_number;
        }
    }

    // If the name is not found, return a null pointer
    return NULL;
}

// Function to delete an entry from the phone book
void delete_entry(char *name) {
    int i;

    // Search for the name in the phone book
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(name, phone_book[i].name) == 0) {
            // If the name is found, remove the entry
            memset(&phone_book[i], 0, sizeof(entry_t));
            return;
        }
    }

    // If the name is not found, return an error message
    printf("Error: Entry not found.\n");
}

int main() {
    // Add some entries to the phone book
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    // Retrieve an entry from the phone book
    char *phone_number = get_entry("John Doe");
    printf("John Doe's phone number is: %s\n", phone_number);

    // Delete an entry from the phone book
    delete_entry("Jane Doe");

    return 0;
}