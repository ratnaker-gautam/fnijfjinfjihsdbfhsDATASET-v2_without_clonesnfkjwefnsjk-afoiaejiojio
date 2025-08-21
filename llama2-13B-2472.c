//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20
#define MAX_ENTRIES 100

// Structure to store a single phone book entry
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} phone_book_entry;

// Array to store all phone book entries
phone_book_entry phone_book[MAX_ENTRIES];

// Function to add a new entry to the phone book
void add_entry(char *name, char *phone_number) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(phone_book[i].name, name) != 0) {
            break;
        }
    }
    if (i == MAX_ENTRIES) {
        printf("Phone book is full, cannot add more entries.\n");
        return;
    }
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone_number, phone_number);
}

// Function to search for an entry in the phone book
phone_book_entry *search_entry(char *name) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }
    return NULL;
}

// Function to remove an entry from the phone book
void remove_entry(char *name) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }
    if (i == MAX_ENTRIES) {
        printf("Entry not found in phone book.\n");
        return;
    }
    memset(phone_book[i].name, 0, MAX_NAME_LENGTH);
    memset(phone_book[i].phone_number, 0, MAX_PHONE_NUMBER_LENGTH);
}

int main() {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
    int choice;

    // Add some initial entries to the phone book
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    printf("Phone Book Example Program\n");

    do {
        printf("Choose an option (1-3):\n");
        printf("1. Add a new entry\n");
        printf("2. Search for an entry\n");
        printf("3. Remove an entry\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter name: ");
                fgets(name, MAX_NAME_LENGTH, stdin);
                printf("Enter phone number: ");
                fgets(phone_number, MAX_PHONE_NUMBER_LENGTH, stdin);
                add_entry(name, phone_number);
                break;

            case 2:
                printf("Enter name to search: ");
                fgets(name, MAX_NAME_LENGTH, stdin);
                phone_book_entry *entry = search_entry(name);
                if (entry != NULL) {
                    printf("Name found, phone number is %s\n", entry->phone_number);
                } else {
                    printf("Name not found in phone book.\n");
                }
                break;

            case 3:
                printf("Enter name to remove: ");
                fgets(name, MAX_NAME_LENGTH, stdin);
                remove_entry(name);
                break;
        }
    } while (choice != 3);

    return 0;
}