//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the phone book structure
typedef struct {
    char name[50];
    char number[20];
} phonebook;

// Function to insert a new entry into the phone book
void insert(phonebook *book, char *name, char *number) {
    // Check if the name already exists
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(book[i].name, name) == 0) {
            printf("Oops! %s already exists in the phone book!\n", name);
            return;
        }
    }

    // If the name doesn't exist, add the new entry
    printf("Adding %s to the phone book...\n", name);
    strcpy(book[i].name, name);
    strcpy(book[i].number, number);
    i++;
}

// Function to search for a name in the phone book
int search(phonebook *book, char *name) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(book[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    // Create a phone book with 100 entries
    phonebook book[100];

    // Insert some entries
    insert(book, "John Doe", "555-1234");
    insert(book, "Jane Doe", "555-5678");
    insert(book, "Bob Smith", "555-9012");

    // Search for some names
    if (search(book, "John Doe") != -1) {
        printf("Found John Doe's number: %d\n", book[search(book, "John Doe")].number);
    } else {
        printf("Oops! John Doe not found in the phone book.\n");
    }

    if (search(book, "Jane Doe") != -1) {
        printf("Found Jane Doe's number: %d\n", book[search(book, "Jane Doe")].number);
    } else {
        printf("Oops! Jane Doe not found in the phone book.\n");
    }

    if (search(book, "Bob Smith") != -1) {
        printf("Found Bob Smith's number: %d\n", book[search(book, "Bob Smith")].number);
    } else {
        printf("Oops! Bob Smith not found in the phone book.\n");
    }

    return 0;
}