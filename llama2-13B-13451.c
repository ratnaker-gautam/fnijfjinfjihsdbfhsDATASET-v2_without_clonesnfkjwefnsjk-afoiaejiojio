//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KINGDOM "Camelot"
#define QUEEN "Guinevere"
#define KNIGHT "Sir Lancelot"
#define WIZARD "Merlin"

// Define a struct for a phone book entry
struct phone_book_entry {
    char name[50];
    char title[20];
    char phone_number[10];
};

// Declare a global variable for the phone book
struct phone_book_entry phone_book[10];

// Function to add an entry to the phone book
void add_entry(char *name, char *title, char *phone_number) {
    int i;

    // Find an empty slot in the phone book
    for (i = 0; i < 10; i++) {
        if (phone_book[i].name[0] == '\0') {
            break;
        }
    }

    // If an empty slot is found, copy the name, title, and phone number
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].title, title);
    strcpy(phone_book[i].phone_number, phone_number);
}

// Function to search the phone book for a specific name
struct phone_book_entry *find_entry(char *name) {
    int i;

    for (i = 0; i < 10; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }

    return NULL;
}

// Function to print the phone book
void print_phone_book() {
    int i;

    for (i = 0; i < 10; i++) {
        printf("%d) %s, %s, %s\n", i + 1, phone_book[i].name, phone_book[i].title, phone_book[i].phone_number);
    }
}

int main() {
    // Add some entries to the phone book
    add_entry("King Arthur", "King of Camelot", "555-1234");
    add_entry("Queen Guinevere", "Queen of Camelot", "555-5678");
    add_entry("Sir Lancelot", "Knight of Camelot", "555-9012");
    add_entry("Merlin", "Wizard of Camelot", "555-1111");

    // Search the phone book for a specific name
    struct phone_book_entry *king = find_entry("King Arthur");
    if (king != NULL) {
        printf("The King's phone number is %s\n", king->phone_number);
    } else {
        printf("The King is not in the phone book\n");
    }

    // Print the entire phone book
    print_phone_book();

    return 0;
}