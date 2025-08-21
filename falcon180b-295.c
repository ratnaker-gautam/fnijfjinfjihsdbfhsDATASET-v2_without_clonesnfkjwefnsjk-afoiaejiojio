//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100 // maximum number of entries in phone book

// structure to store a single phone book entry
typedef struct {
    char name[50]; // name of the person
    char phone_number[15]; // phone number of the person
} PhoneBookEntry;

// function to add a new entry to the phone book
void add_entry(PhoneBookEntry* phone_book, int num_entries, char* name, char* phone_number) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Phone book is full. Cannot add more entries.\n");
        return;
    }

    // copy the name and phone number to the new entry
    strcpy(phone_book[num_entries].name, name);
    strcpy(phone_book[num_entries].phone_number, phone_number);

    // increment the number of entries
    num_entries++;
}

// function to search for an entry in the phone book
int search_entry(PhoneBookEntry* phone_book, int num_entries, char* name) {
    int i;

    // search for the name in the phone book
    for (i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            // name found, return the index of the entry
            return i;
        }
    }

    // name not found, return -1
    return -1;
}

// function to print the phone book
void print_phone_book(PhoneBookEntry* phone_book, int num_entries) {
    printf("Phone Book:\n");
    printf("-----------------\n");
    printf("Name\t\tPhone Number\n");
    printf("-----------------\n");

    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s\t\t%s\n", phone_book[i].name, phone_book[i].phone_number);
    }
}

int main() {
    PhoneBookEntry phone_book[MAX_ENTRIES]; // initialize the phone book
    int num_entries = 0; // initialize the number of entries

    // add some entries to the phone book
    add_entry(phone_book, num_entries, "John Doe", "123-456-7890");
    add_entry(phone_book, num_entries, "Jane Doe", "987-654-3210");

    // print the phone book
    print_phone_book(phone_book, num_entries);

    // search for an entry in the phone book
    int index = search_entry(phone_book, num_entries, "John Doe");

    if (index == -1) {
        printf("Entry not found.\n");
    } else {
        printf("Entry found at index %d.\n", index);
    }

    return 0;
}