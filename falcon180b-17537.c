//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the mailing list
#define MAX_LIST_SIZE 1000

// Define the size of each entry in the mailing list
#define ENTRY_SIZE 50

// Define the structure of each entry in the mailing list
typedef struct {
    char name[ENTRY_SIZE];
    char email[ENTRY_SIZE];
} mailing_list_entry;

// Define the mailing list
mailing_list_entry mailing_list[MAX_LIST_SIZE];

// Define the number of entries in the mailing list
int num_entries = 0;

// Function to add an entry to the mailing list
void add_entry(char* name, char* email) {
    // Check if the mailing list is full
    if (num_entries >= MAX_LIST_SIZE) {
        printf("Error: Mailing list is full.\n");
        return;
    }

    // Add the entry to the mailing list
    strncpy(mailing_list[num_entries].name, name, ENTRY_SIZE);
    strncpy(mailing_list[num_entries].email, email, ENTRY_SIZE);
    num_entries++;
}

// Function to remove an entry from the mailing list
void remove_entry(int index) {
    // Check if the index is out of bounds
    if (index < 0 || index >= num_entries) {
        printf("Error: Index out of bounds.\n");
        return;
    }

    // Remove the entry from the mailing list
    num_entries--;
    for (int i = index; i < num_entries; i++) {
        strncpy(mailing_list[i].name, mailing_list[i+1].name, ENTRY_SIZE);
        strncpy(mailing_list[i].email, mailing_list[i+1].email, ENTRY_SIZE);
    }
}

// Function to print the mailing list
void print_list() {
    printf("Mailing List:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s %s\n", mailing_list[i].name, mailing_list[i].email);
    }
}

// Main function
int main() {
    // Initialize the mailing list
    num_entries = 0;
    for (int i = 0; i < MAX_LIST_SIZE; i++) {
        strcpy(mailing_list[i].name, "");
        strcpy(mailing_list[i].email, "");
    }

    // Example usage
    add_entry("John Doe", "johndoe@example.com");
    add_entry("Jane Doe", "janedoe@example.com");
    print_list();
    remove_entry(0);
    print_list();

    return 0;
}