//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: visionary
// The Celestial Phone Book

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LEN 256
#define MAX_NUMBER_LEN 32
#define MAX_ENTRIES 1000

// Structure to store contact information
typedef struct {
    char name[MAX_NAME_LEN];
    char number[MAX_NUMBER_LEN];
    int frequency;
} contact_t;

// Function to read and store contact information
void read_contacts(contact_t *contacts, int max_entries) {
    int i, j;
    char line[1024];

    for (i = 0; i < max_entries; i++) {
        printf("Enter contact %d information: ", i + 1);
        fgets(line, 1024, stdin);
        sscanf(line, "%255s %31s %d", contacts[i].name, contacts[i].number, &contacts[i].frequency);
    }
}

// Function to search for a contact by name
int search_contact(contact_t *contacts, int max_entries, char *name) {
    int i;

    for (i = 0; i < max_entries; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            return i + 1;
        }
    }

    return -1;
}

// Function to display contact information
void display_contacts(contact_t *contacts, int max_entries) {
    int i;

    for (i = 0; i < max_entries; i++) {
        printf("%d. %s (%s, %d frequency)\n", i + 1, contacts[i].name, contacts[i].number, contacts[i].frequency);
    }
}

// Main program
int main() {
    int max_entries = 1000;
    contact_t contacts[max_entries];

    // Read and store contact information
    read_contacts(contacts, max_entries);

    // Search for a contact by name
    int found = search_contact(contacts, max_entries, "Alice");

    // Display contact information
    display_contacts(contacts, max_entries);

    return 0;
}