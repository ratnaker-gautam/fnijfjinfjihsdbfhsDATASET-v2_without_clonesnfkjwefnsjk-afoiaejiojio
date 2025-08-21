//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20
#define MAX_ENTRIES 100

// Structure to store phone book entries
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} phone_book_entry;

// Function to add a new entry to the phone book
void add_entry(phone_book_entry *phone_book, char *name, char *phone_number) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(phone_book[i].name, name) != 0) {
            break;
        }
    }
    if (i == MAX_ENTRIES) {
        printf("Phone book is full. Please delete some entries before adding more.\n");
        return;
    }
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone_number, phone_number);
}

// Function to search for an entry in the phone book
phone_book_entry *search_entry(phone_book_entry *phone_book, char *name) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }
    return NULL;
}

// Function to delete an entry from the phone book
void delete_entry(phone_book_entry *phone_book, int index) {
    if (index < 0 || index >= MAX_ENTRIES) {
        printf("Invalid index. Please try again.\n");
        return;
    }
    memmove(phone_book + index, phone_book + index + 1, (MAX_ENTRIES - index - 1) * sizeof(phone_book_entry));
    phone_book[MAX_ENTRIES - 1].name[0] = '\0';
    phone_book[MAX_ENTRIES - 1].phone_number[0] = '\0';
}

int main() {
    // Create a phone book with 100 entries
    phone_book_entry phone_book[MAX_ENTRIES];
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone_number[0] = '\0';
    }

    // Add some entries to the phone book
    add_entry(phone_book, "John Doe", "555-1234");
    add_entry(phone_book, "Jane Doe", "555-5678");
    add_entry(phone_book, "Bob Smith", "555-9012");

    // Search for an entry in the phone book
    phone_book_entry *entry = search_entry(phone_book, "Jane Doe");
    if (entry != NULL) {
        printf("Found entry for Jane Doe with phone number 555-5678.\n");
    } else {
        printf("No entry found for Jane Doe.\n");
    }

    // Delete an entry from the phone book
    delete_entry(phone_book, 1);

    // Print the phone book
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (phone_book[i].name[0] != '\0') {
            printf("%d: %s (%s)\n", i, phone_book[i].name, phone_book[i].phone_number);
        }
    }

    return 0;
}