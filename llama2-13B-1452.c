//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a struct to represent a phone book entry
struct phone_entry {
    char name[50];
    char number[20];
};

// Define a function to read a phone book entry from the user
void read_entry(struct phone_entry *entry) {
    printf("Enter name: ");
    fgets(entry->name, 50, stdin);
    printf("Enter number: ");
    fgets(entry->number, 20, stdin);
}

// Define a function to print a phone book entry
void print_entry(struct phone_entry entry) {
    printf("Name: %s\nNumber: %s\n", entry.name, entry.number);
}

// Define a function to search for a phone book entry
struct phone_entry *search_entry(struct phone_entry entries[], char *name) {
    int i;
    for (i = 0; i < sizeof(entries) / sizeof(entries[0]); i++) {
        if (strcmp(entries[i].name, name) == 0) {
            return &entries[i];
        }
    }
    return NULL;
}

int main() {
    // Create an array of phone book entries
    struct phone_entry entries[5];
    for (int i = 0; i < sizeof(entries) / sizeof(entries[0]); i++) {
        read_entry(&entries[i]);
    }

    // Print the phone book
    for (int i = 0; i < sizeof(entries) / sizeof(entries[0]); i++) {
        print_entry(entries[i]);
    }

    // Search for a phone book entry
    struct phone_entry *found = search_entry(entries, "John Doe");
    if (found != NULL) {
        printf("Found phone number for John Doe: %s\n", found->number);
    } else {
        printf("No phone number found for John Doe\n");
    }

    return 0;
}