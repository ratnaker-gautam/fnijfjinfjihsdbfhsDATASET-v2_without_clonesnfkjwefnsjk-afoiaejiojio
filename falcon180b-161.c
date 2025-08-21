//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LEN 50
#define MAX_NUMBER_LEN 20

// Define a structure for each phone book entry
typedef struct {
    char name[MAX_NAME_LEN];
    char number[MAX_NUMBER_LEN];
} Entry;

// Function to compare two entries based on their names
int compareNames(const void *a, const void *b) {
    const Entry *entryA = (const Entry *)a;
    const Entry *entryB = (const Entry *)b;

    return strcmp(entryA->name, entryB->name);
}

// Function to compare two entries based on their phone numbers
int compareNumbers(const void *a, const void *b) {
    const Entry *entryA = (const Entry *)a;
    const Entry *entryB = (const Entry *)b;

    return strcmp(entryA->number, entryB->number);
}

// Function to print the phone book
void printPhoneBook(Entry *phoneBook, int numEntries) {
    printf("Phone Book:\n");
    printf("-----------------\n");

    for (int i = 0; i < numEntries; i++) {
        printf("%s: %s\n", phoneBook[i].name, phoneBook[i].number);
    }
}

// Function to search for a specific entry in the phone book
int searchPhoneBook(Entry *phoneBook, int numEntries, const char *name) {
    qsort(phoneBook, numEntries, sizeof(Entry), compareNames);

    for (int i = 0; i < numEntries; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    Entry phoneBook[MAX_ENTRIES];
    int numEntries = 0;

    // Initialize the phone book with some entries
    strcpy(phoneBook[numEntries].name, "Romeo");
    strcpy(phoneBook[numEntries].number, "555-1234");
    numEntries++;

    strcpy(phoneBook[numEntries].name, "Juliet");
    strcpy(phoneBook[numEntries].number, "555-5678");
    numEntries++;

    // Print the initial phone book
    printPhoneBook(phoneBook, numEntries);

    // Search for an entry
    int index = searchPhoneBook(phoneBook, numEntries, "Juliet");

    if (index >= 0) {
        printf("Found entry for %s:\n", phoneBook[index].name);
        printf("Phone number: %s\n", phoneBook[index].number);
    } else {
        printf("Entry not found.\n");
    }

    return 0;
}