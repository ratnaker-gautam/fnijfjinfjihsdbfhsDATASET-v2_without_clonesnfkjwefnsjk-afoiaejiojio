//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 20
#define PHONE_BOOK_SIZE 100

// Structure to store name and phone number
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} phonebook_entry;

// Function to add a new entry to the phone book
void add_entry(phonebook_entry *phonebook, int size, char *name, char *phone_number) {
    int i;
    for (i = 0; i < size; i++) {
        if (phonebook[i].name[0] == '\0') {
            strcpy(phonebook[i].name, name);
            strcpy(phonebook[i].phone_number, phone_number);
            break;
        }
    }
    if (i == size) {
        printf("Phone book is full, cannot add new entry\n");
    }
}

// Function to remove an entry from the phone book
void remove_entry(phonebook_entry *phonebook, int size, char *name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            break;
        }
    }
    if (i != size) {
        memset(&phonebook[i], 0, sizeof(phonebook_entry));
    }
}

// Function to search for a name in the phone book
int search_entry(phonebook_entry *phonebook, int size, char *name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to display the phone book
void display_phonebook(phonebook_entry *phonebook, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d. %s %s\n", i + 1, phonebook[i].name, phonebook[i].phone_number);
    }
}

int main() {
    // Initialize phone book with 100 entries
    phonebook_entry phonebook[PHONE_BOOK_SIZE];
    int size = PHONE_BOOK_SIZE;

    // Add some entries to the phone book
    add_entry(phonebook, size, "John Doe", "555-1234");
    add_entry(phonebook, size, "Jane Doe", "555-5678");
    add_entry(phonebook, size, "Bob Smith", "555-9012");

    // Remove an entry from the phone book
    remove_entry(phonebook, size, "Jane Doe");

    // Search for a name in the phone book
    int index = search_entry(phonebook, size, "John Doe");
    if (index != -1) {
        printf("Found John Doe at index %d\n", index + 1);
    } else {
        printf("No such name in the phone book\n");
    }

    // Display the phone book
    display_phonebook(phonebook, size);

    return 0;
}