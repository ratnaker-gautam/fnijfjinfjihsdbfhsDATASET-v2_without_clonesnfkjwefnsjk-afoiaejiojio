//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a phone book entry
typedef struct {
    char name[32];
    char phone[16];
} phonebook_entry;

// Define the phone book
#define MAX_ENTRIES 100
int num_entries = 0;
phonebook_entry entries[MAX_ENTRIES];

// Function to add a new entry to the phone book
void add_entry(char* name, char* phone) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: phone book is full.\n");
        return;
    }
    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].phone, phone);
    num_entries++;
}

// Function to search for an entry in the phone book
int search_entry(char* name) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Found entry:\n");
            printf("Name: %s\n", entries[i].name);
            printf("Phone: %s\n", entries[i].phone);
            return i;
        }
    }
    return -1;
}

// Function to delete an entry from the phone book
void delete_entry(int index) {
    if (index >= num_entries || index < 0) {
        printf("Error: invalid index.\n");
        return;
    }
    num_entries--;
    for (int i = index; i < num_entries; i++) {
        entries[i] = entries[i+1];
    }
}

// Function to print the entire phone book
void print_phonebook() {
    printf("Phone book:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("Entry %d:\n", i+1);
        printf("Name: %s\n", entries[i].name);
        printf("Phone: %s\n\n", entries[i].phone);
    }
}

int main() {
    // Example usage
    add_entry("Alice", "555-1234");
    add_entry("Bob", "555-5678");
    print_phonebook();
    int index = search_entry("Alice");
    if (index!= -1) {
        delete_entry(index);
        print_phonebook();
    }
    return 0;
}