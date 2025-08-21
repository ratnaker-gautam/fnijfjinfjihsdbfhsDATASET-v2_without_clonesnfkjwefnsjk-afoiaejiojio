//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LENGTH 50
#define MAX_NUMBER_LENGTH 20

// Structure for a phone book entry
typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} Entry;

// Function to add an entry to the phone book
void add_entry(Entry entries[], int num_entries, char* name, char* number) {
    if (num_entries == MAX_ENTRIES) {
        printf("The phone book is full!\n");
        return;
    }
    
    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].number, number);
    
    num_entries++;
}

// Function to search for an entry in the phone book
int search_entry(Entry entries[], int num_entries, char* name) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Found entry for %s: %s\n", name, entries[i].number);
            return i;
        }
    }
    
    printf("No entry found for %s.\n", name);
    return -1;
}

// Function to delete an entry from the phone book
void delete_entry(Entry entries[], int num_entries, int index) {
    if (index >= 0 && index < num_entries) {
        for (int i = index; i < num_entries - 1; i++) {
            strcpy(entries[i].name, entries[i+1].name);
            strcpy(entries[i].number, entries[i+1].number);
        }
        
        num_entries--;
    } else {
        printf("Invalid index.\n");
    }
}

// Function to print the entire phone book
void print_phonebook(Entry entries[], int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        printf("%s: %s\n", entries[i].name, entries[i].number);
    }
}

int main() {
    Entry phonebook[MAX_ENTRIES];
    int num_entries = 0;
    
    // Initialize the phone book with some entries
    add_entry(phonebook, num_entries, "Sir Lancelot", "555-1234");
    add_entry(phonebook, num_entries, "King Arthur", "555-5678");
    add_entry(phonebook, num_entries, "Merlin", "555-9012");
    
    // Print the entire phone book
    printf("Phone Book:\n");
    print_phonebook(phonebook, num_entries);
    
    // Search for an entry
    int index = search_entry(phonebook, num_entries, "Sir Lancelot");
    if (index!= -1) {
        printf("\nFound entry at index %d.\n", index);
    }
    
    // Delete an entry
    delete_entry(phonebook, num_entries, 1); // Delete King Arthur's entry
    printf("\nDeleted King Arthur's entry.\n");
    
    // Print the updated phone book
    printf("Updated Phone Book:\n");
    print_phonebook(phonebook, num_entries);
    
    return 0;
}