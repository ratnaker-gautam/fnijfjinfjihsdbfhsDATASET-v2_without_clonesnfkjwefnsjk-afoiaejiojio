//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

// Struct to hold phone book entries
typedef struct {
    char name[50];
    char phone[15];
} Entry;

// Function to add a new entry to the phone book
void add_entry(Entry* entries, int num_entries, char* name, char* phone) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Phone book is full. Cannot add new entry.\n");
        return;
    }

    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].phone, phone);
    num_entries++;
}

// Function to search for an entry in the phone book
int search_entry(Entry* entries, int num_entries, char* name) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Name: %s\nPhone: %s\n", entries[i].name, entries[i].phone);
            return 1;
        }
    }

    printf("Entry not found.\n");
    return 0;
}

// Function to delete an entry from the phone book
void delete_entry(Entry* entries, int num_entries, char* name) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            for (int j = i; j < num_entries - 1; j++) {
                strcpy(entries[j].name, entries[j + 1].name);
                strcpy(entries[j].phone, entries[j + 1].phone);
            }

            num_entries--;
            break;
        }
    }
}

// Function to display the phone book
void display_phonebook(Entry* entries, int num_entries) {
    printf("Phone book:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("Name: %s\nPhone: %s\n", entries[i].name, entries[i].phone);
    }
}

int main() {
    Entry entries[MAX_ENTRIES];
    int num_entries = 0;

    // Initialize phone book
    memset(entries, 0, sizeof(entries));

    // Add some entries
    add_entry(entries, num_entries, "John", "123-456-7890");
    add_entry(entries, num_entries, "Jane", "987-654-3210");

    // Display phone book
    display_phonebook(entries, num_entries);

    // Search for an entry
    search_entry(entries, num_entries, "John");

    // Delete an entry
    delete_entry(entries, num_entries, "John");

    // Display phone book again
    display_phonebook(entries, num_entries);

    return 0;
}