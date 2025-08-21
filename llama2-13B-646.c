//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store phone book entries
struct phone_entry {
    char name[50];
    char number[20];
    int flags;
};

// Global variable to store the phone book
struct phone_entry phone_book[10];

// Function to add a new entry to the phone book
void add_entry(char *name, char *number) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(phone_book[i].name, name) != 0) {
            break;
        }
    }
    if (i == 10) {
        printf("Phone book is full, cannot add more entries!\n");
        return;
    }
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].number, number);
    phone_book[i].flags = 0;
}

// Function to remove an entry from the phone book
void remove_entry(char *name) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }
    if (i == 10) {
        printf("Entry not found in phone book!\n");
        return;
    }
    memset(phone_book[i].name, 0, 50);
    memset(phone_book[i].number, 0, 20);
    phone_book[i].flags = 0;
}

// Function to search for an entry in the phone book
int search_entry(char *name) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print the phone book
void print_phone_book() {
    int i;
    for (i = 0; i < 10; i++) {
        printf("%d: %s %s\n", i, phone_book[i].name, phone_book[i].number);
    }
}

int main() {
    srand(time(NULL));

    // Add some entries to the phone book
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    // Search for an entry
    int index = search_entry("Jane Doe");
    if (index != -1) {
        printf("Jane Doe's number is %s\n", phone_book[index].number);
    } else {
        printf("Jane Doe not found in phone book\n");
    }

    // Remove an entry
    remove_entry("Bob Smith");

    // Print the phone book
    print_phone_book();

    return 0;
}