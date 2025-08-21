//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: multi-threaded
/*
 * A multi-threaded C Phone Book example program
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define a structure to store phone book entries
typedef struct {
    char name[100];
    char phone[100];
} PhoneBookEntry;

// Define a structure to store phone book data
typedef struct {
    PhoneBookEntry *entries;
    int num_entries;
} PhoneBookData;

// Function to print phone book data
void print_phone_book(PhoneBookData *data) {
    for (int i = 0; i < data->num_entries; i++) {
        printf("%s - %s\n", data->entries[i].name, data->entries[i].phone);
    }
}

// Function to add a phone book entry
void add_phone_book_entry(PhoneBookData *data, char *name, char *phone) {
    // Check if the name is already in the phone book
    for (int i = 0; i < data->num_entries; i++) {
        if (strcmp(data->entries[i].name, name) == 0) {
            // If the name is already in the phone book, update the phone number
            strcpy(data->entries[i].phone, phone);
            return;
        }
    }
    // If the name is not in the phone book, add a new entry
    PhoneBookEntry entry;
    strcpy(entry.name, name);
    strcpy(entry.phone, phone);
    data->entries = realloc(data->entries, (data->num_entries + 1) * sizeof(PhoneBookEntry));
    data->entries[data->num_entries] = entry;
    data->num_entries++;
}

// Function to search for a phone book entry
void search_phone_book(PhoneBookData *data, char *name) {
    // Search for the name in the phone book
    for (int i = 0; i < data->num_entries; i++) {
        if (strcmp(data->entries[i].name, name) == 0) {
            printf("Found %s's phone number: %s\n", name, data->entries[i].phone);
            return;
        }
    }
    printf("Could not find %s's phone number\n", name);
}

int main() {
    // Create a phone book data structure
    PhoneBookData data;
    data.num_entries = 0;
    data.entries = NULL;

    // Add some phone book entries
    add_phone_book_entry(&data, "Alice", "123-456-7890");
    add_phone_book_entry(&data, "Bob", "987-654-3210");
    add_phone_book_entry(&data, "Charlie", "098-765-4321");

    // Search for a phone book entry
    search_phone_book(&data, "Alice");

    // Print the phone book data
    print_phone_book(&data);

    return 0;
}