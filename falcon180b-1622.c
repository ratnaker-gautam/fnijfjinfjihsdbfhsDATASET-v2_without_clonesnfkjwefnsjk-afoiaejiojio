//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBER_LENGTH 15
#define MAX_PHONE_BOOK_ENTRIES 1000

// Define the structure of each phone book entry
typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} PhoneBookEntry;

// Define the phone book
typedef struct {
    int numEntries;
    PhoneBookEntry entries[MAX_PHONE_BOOK_ENTRIES];
} PhoneBook;

// Function to initialize a new phone book
void initPhoneBook(PhoneBook* pb) {
    pb->numEntries = 0;
    memset(pb->entries, 0, sizeof(PhoneBookEntry) * MAX_PHONE_BOOK_ENTRIES);
}

// Function to add a new entry to the phone book
void addEntry(PhoneBook* pb, char* name, char* number) {
    if (pb->numEntries >= MAX_PHONE_BOOK_ENTRIES) {
        printf("Phone book is full.\n");
        return;
    }

    strncpy(pb->entries[pb->numEntries].name, name, MAX_NAME_LENGTH);
    strncpy(pb->entries[pb->numEntries].number, number, MAX_NUMBER_LENGTH);

    pb->numEntries++;
}

// Function to search for an entry in the phone book
int searchEntry(PhoneBook* pb, char* name) {
    for (int i = 0; i < pb->numEntries; i++) {
        if (strcmp(pb->entries[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to display the phone book
void displayPhoneBook(PhoneBook* pb) {
    printf("Name\tNumber\n");

    for (int i = 0; i < pb->numEntries; i++) {
        printf("%s\t%s\n", pb->entries[i].name, pb->entries[i].number);
    }
}

// Main function
int main() {
    PhoneBook pb;
    initPhoneBook(&pb);

    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];

    while (1) {
        printf("Enter name: ");
        scanf("%s", name);

        if (strcmp(name, "exit") == 0) {
            break;
        }

        printf("Enter number: ");
        scanf("%s", number);

        addEntry(&pb, name, number);
    }

    while (1) {
        printf("Enter name to search: ");
        scanf("%s", name);

        int index = searchEntry(&pb, name);

        if (index == -1) {
            printf("Entry not found.\n");
        } else {
            printf("Name: %s\nNumber: %s\n", pb.entries[index].name, pb.entries[index].number);
        }

        printf("Press enter to continue...\n");
        getchar();
    }

    return 0;
}