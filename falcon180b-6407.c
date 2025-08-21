//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LEN 50
#define MAX_NUMBER_LEN 20

// Define the structure for each phone book entry
typedef struct {
    char name[MAX_NAME_LEN];
    char number[MAX_NUMBER_LEN];
} Entry;

// Define the phone book itself
typedef struct {
    int numEntries;
    Entry entries[MAX_ENTRIES];
} PhoneBook;

// Function to initialize a new phone book
void initPhoneBook(PhoneBook* pb) {
    pb->numEntries = 0;
}

// Function to add an entry to the phone book
void addEntry(PhoneBook* pb, char* name, char* number) {
    if (pb->numEntries >= MAX_ENTRIES) {
        printf("Phone book is full!\n");
        return;
    }

    // Copy the name and number into the phone book
    strncpy(pb->entries[pb->numEntries].name, name, MAX_NAME_LEN);
    strncpy(pb->entries[pb->numEntries].number, number, MAX_NUMBER_LEN);

    // Increment the number of entries
    pb->numEntries++;
}

// Function to search for an entry by name
int searchByName(PhoneBook* pb, char* name) {
    for (int i = 0; i < pb->numEntries; i++) {
        if (strcmp(pb->entries[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to search for an entry by number
int searchByNumber(PhoneBook* pb, char* number) {
    for (int i = 0; i < pb->numEntries; i++) {
        if (strcmp(pb->entries[i].number, number) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print the entire phone book
void printPhoneBook(PhoneBook* pb) {
    printf("Phone Book:\n");
    for (int i = 0; i < pb->numEntries; i++) {
        printf("%s - %s\n", pb->entries[i].name, pb->entries[i].number);
    }
}

int main() {
    PhoneBook pb;
    initPhoneBook(&pb);

    // Add some entries
    addEntry(&pb, "Alice", "555-1234");
    addEntry(&pb, "Bob", "555-5678");
    addEntry(&pb, "Charlie", "555-9012");

    // Print the phone book
    printPhoneBook(&pb);

    // Search for entries
    int index = searchByName(&pb, "Alice");
    if (index!= -1) {
        printf("Found Alice at index %d\n", index);
    }
    index = searchByNumber(&pb, "555-1234");
    if (index!= -1) {
        printf("Found Alice at index %d\n", index);
    }

    return 0;
}