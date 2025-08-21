//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PHONE_BOOK_SIZE 100
#define PHONE_NUMBER_LENGTH 10

// Declare global variables
int num_entries = 0;
struct phone_entry {
    char name[20];
    char number[PHONE_NUMBER_LENGTH];
} entries[PHONE_BOOK_SIZE];

// Function to add an entry to the phone book
void add_entry(char *name, char *number) {
    if (num_entries < PHONE_BOOK_SIZE) {
        strcpy(entries[num_entries].name, name);
        strcpy(entries[num_entries].number, number);
        num_entries++;
    } else {
        printf("Sorry, phone book is full! Maybe you should try a different number...\n");
    }
}

// Function to look up an entry in the phone book
char *lookup_entry(char *name) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(name, entries[i].name) == 0) {
            return entries[i].number;
        }
    }

    return "Nobody home... try again!";
}

int main() {
    char name[20];
    char number[PHONE_NUMBER_LENGTH];

    // Add some entries to the phone book
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    // Look up some entries in the phone book
    printf("Looking up John Doe...\n");
    printf("%s\n", lookup_entry("John Doe"));

    printf("Looking up Jane Doe...\n");
    printf("%s\n", lookup_entry("Jane Doe"));

    printf("Looking up Bob Smith...\n");
    printf("%s\n", lookup_entry("Bob Smith"));

    return 0;
}