//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: scalable
/*
 * C Phone Book Example Program in a Scalable Style
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

// Define the maximum number of entries in the phone book
#define MAX_ENTRIES 1000

// Define the maximum length of a name and phone number
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 10

// Define the structure for a phone book entry
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
} Entry;

// Define the structure for a phone book
typedef struct {
    Entry entries[MAX_ENTRIES];
    int num_entries;
} PhoneBook;

// Function to add a new entry to the phone book
void add_entry(PhoneBook *phone_book, const char *name, const char *phone) {
    assert(phone_book != NULL);
    assert(name != NULL);
    assert(phone != NULL);

    // Check if the phone book is full
    if (phone_book->num_entries >= MAX_ENTRIES) {
        printf("Phone book is full\n");
        return;
    }

    // Copy the name and phone number into the next available entry
    strcpy(phone_book->entries[phone_book->num_entries].name, name);
    strcpy(phone_book->entries[phone_book->num_entries].phone, phone);

    // Increment the number of entries in the phone book
    phone_book->num_entries++;
}

// Function to find an entry in the phone book
Entry *find_entry(PhoneBook *phone_book, const char *name) {
    assert(phone_book != NULL);
    assert(name != NULL);

    // Loop through the entries in the phone book
    for (int i = 0; i < phone_book->num_entries; i++) {
        // Check if the current entry matches the name
        if (strcmp(phone_book->entries[i].name, name) == 0) {
            // If a match is found, return the entry
            return &phone_book->entries[i];
        }
    }

    // If no match is found, return NULL
    return NULL;
}

// Function to display the contents of the phone book
void display_phone_book(PhoneBook *phone_book) {
    assert(phone_book != NULL);

    // Loop through the entries in the phone book
    for (int i = 0; i < phone_book->num_entries; i++) {
        // Display the name and phone number of the current entry
        printf("%s: %s\n", phone_book->entries[i].name, phone_book->entries[i].phone);
    }
}

int main(void) {
    // Create a new phone book
    PhoneBook phone_book;

    // Add some entries to the phone book
    add_entry(&phone_book, "Alice", "1234567890");
    add_entry(&phone_book, "Bob", "0987654321");
    add_entry(&phone_book, "Charlie", "1112223333");

    // Find an entry in the phone book
    Entry *entry = find_entry(&phone_book, "Bob");
    if (entry != NULL) {
        printf("Found entry: %s: %s\n", entry->name, entry->phone);
    } else {
        printf("Entry not found\n");
    }

    // Display the contents of the phone book
    display_phone_book(&phone_book);

    return 0;
}