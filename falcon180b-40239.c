//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000

// Define the structure for a phone book entry
typedef struct {
    char name[50];
    char phone[20];
} entry;

int num_entries = 0; // Keep track of the number of entries in the phone book
entry phone_book[MAX_ENTRIES]; // Define the phone book array

// Function to add a new entry to the phone book
void add_entry(char* name, char* phone) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Phone book is full. Cannot add new entry.\n");
        return;
    }

    strcpy(phone_book[num_entries].name, name);
    strcpy(phone_book[num_entries].phone, phone);

    num_entries++;
}

// Function to search for an entry in the phone book
int search_entry(char* name) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to display all entries in the phone book
void display_entries() {
    printf("Phone Book:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", phone_book[i].name, phone_book[i].phone);
    }
}

// Function to delete an entry from the phone book
void delete_entry(char* name) {
    int index = search_entry(name);

    if (index == -1) {
        printf("Entry not found.\n");
        return;
    }

    for (int i = index; i < num_entries - 1; i++) {
        strcpy(phone_book[i].name, phone_book[i+1].name);
        strcpy(phone_book[i].phone, phone_book[i+1].phone);
    }

    num_entries--;
}

int main() {
    add_entry("John Doe", "555-1234");
    add_entry("Jane Smith", "555-5678");
    add_entry("Bob Johnson", "555-9012");

    display_entries();

    delete_entry("Jane Smith");

    display_entries();

    return 0;
}