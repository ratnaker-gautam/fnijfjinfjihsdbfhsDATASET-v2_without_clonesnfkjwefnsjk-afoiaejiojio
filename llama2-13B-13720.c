//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 50
#define MAX_PHONE_LEN 20
#define MAX_ENTRIES 100

// Structure to store phone book entries
typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
} entry_t;

// Function to search for an entry in the phone book
entry_t *search_entry(entry_t *phone_book, char *name) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }
    return NULL;
}

// Function to add a new entry to the phone book
void add_entry(entry_t *phone_book, char *name, char *phone) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (phone_book[i].name[0] == '\0') {
            strcpy(phone_book[i].name, name);
            strcpy(phone_book[i].phone, phone);
            return;
        }
    }
    printf("Phone book full, cannot add new entry!\n");
}

// Function to delete an entry from the phone book
void delete_entry(entry_t *phone_book, char *name) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            memset(phone_book[i].name, '\0', MAX_NAME_LEN);
            memset(phone_book[i].phone, '\0', MAX_PHONE_LEN);
            return;
        }
    }
    printf("Entry not found in phone book!\n");
}

// Main function
int main() {
    entry_t phone_book[MAX_ENTRIES];
    int i;

    // Initialize phone book with some default entries
    for (i = 0; i < MAX_ENTRIES; i++) {
        strcpy(phone_book[i].name, "John Doe");
        strcpy(phone_book[i].phone, "555-1234");
    }

    // Add some new entries
    add_entry(phone_book, "Jane Doe", "555-5678");
    add_entry(phone_book, "Bob Smith", "555-9012");

    // Search for an entry
    entry_t *entry = search_entry(phone_book, "Jane Doe");
    if (entry != NULL) {
        printf("Found entry for Jane Doe with phone number %s\n", entry->phone);
    } else {
        printf("Entry not found in phone book\n");
    }

    // Delete an entry
    delete_entry(phone_book, "Bob Smith");

    // Print the remaining entries
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (phone_book[i].name[0] != '\0') {
            printf("%d. %s %s\n", i + 1, phone_book[i].name, phone_book[i].phone);
        }
    }

    return 0;
}