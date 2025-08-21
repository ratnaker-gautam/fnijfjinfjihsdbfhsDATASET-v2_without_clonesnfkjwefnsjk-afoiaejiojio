//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_MAX_SIZE 1000
#define PHONE_BOOK_ENTRY_SIZE 50

// Structure to store phone book entries
typedef struct {
    char name[PHONE_BOOK_ENTRY_SIZE];
    char phone_number[PHONE_BOOK_ENTRY_SIZE];
    time_t last_call;
} phone_book_entry_t;

// Array to store phone book entries
phone_book_entry_t phone_book[PHONE_BOOK_MAX_SIZE];

// Function to add a new entry to the phone book
void add_entry(char *name, char *phone_number) {
    int i;

    // Check if the phone book is full
    if (sizeof(phone_book) == PHONE_BOOK_MAX_SIZE) {
        printf("Phone book is full. Cannot add new entry.\n");
        return;
    }

    // Find an empty slot in the phone book
    for (i = 0; i < PHONE_BOOK_MAX_SIZE; i++) {
        if (phone_book[i].name[0] == '\0') {
            break;
        }
    }

    // Add the new entry to the phone book
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone_number, phone_number);
    phone_book[i].last_call = time(NULL);

    // Print the updated phone book
    printf("Phone book updated:\n");
    for (i = 0; i < PHONE_BOOK_MAX_SIZE; i++) {
        printf("Name: %s, Phone Number: %s, Last Call: %s\n",
            phone_book[i].name, phone_book[i].phone_number, ctime(&phone_book[i].last_call));
    }
}

// Function to search for a specific entry in the phone book
phone_book_entry_t *search_entry(char *name) {
    int i;

    for (i = 0; i < PHONE_BOOK_MAX_SIZE; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }

    return NULL;
}

// Function to print the phone book
void print_phone_book() {
    int i;

    for (i = 0; i < PHONE_BOOK_MAX_SIZE; i++) {
        printf("Name: %s, Phone Number: %s, Last Call: %s\n",
            phone_book[i].name, phone_book[i].phone_number, ctime(&phone_book[i].last_call));
    }
}

int main() {
    char name[PHONE_BOOK_ENTRY_SIZE];
    char phone_number[PHONE_BOOK_ENTRY_SIZE];

    // Add some entries to the phone book
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    // Search for an entry in the phone book
    phone_book_entry_t *entry = search_entry("John Doe");

    // Print the phone book
    print_phone_book();

    return 0;
}