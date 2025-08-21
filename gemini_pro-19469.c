//GEMINI-pro DATASET v1.0 Category: Password management ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASSWORD_LENGTH 100

// Define the number of password entries
#define NUM_PASSWORD_ENTRIES 10

// Define the structure of a password entry
typedef struct password_entry {
    char name[100];
    char password[MAX_PASSWORD_LENGTH];
} password_entry;

// Define the array of password entries
password_entry password_entries[NUM_PASSWORD_ENTRIES];

// Function to add a new password entry
void add_password_entry(char *name, char *password) {
    // Find the first empty entry in the array
    int i;
    for (i = 0; i < NUM_PASSWORD_ENTRIES; i++) {
        if (strlen(password_entries[i].name) == 0) {
            break;
        }
    }

    // If there is no empty entry, return an error
    if (i == NUM_PASSWORD_ENTRIES) {
        printf("Error: No more space for new password entries.\n");
        return;
    }

    // Copy the name and password into the entry
    strcpy(password_entries[i].name, name);
    strcpy(password_entries[i].password, password);
}

// Function to find a password entry by name
password_entry *find_password_entry(char *name) {
    // Iterate over the array of entries
    int i;
    for (i = 0; i < NUM_PASSWORD_ENTRIES; i++) {
        // If the name matches, return the entry
        if (strcmp(password_entries[i].name, name) == 0) {
            return &password_entries[i];
        }
    }

    // If no entry is found, return NULL
    return NULL;
}

// Function to delete a password entry by name
void delete_password_entry(char *name) {
    // Find the entry by name
    password_entry *entry = find_password_entry(name);

    // If the entry is not found, return an error
    if (entry == NULL) {
        printf("Error: No password entry found for name \"%s\".\n", name);
        return;
    }

    // Delete the entry by setting the name and password to empty strings
    strcpy(entry->name, "");
    strcpy(entry->password, "");
}

// Function to print all password entries
void print_password_entries() {
    // Iterate over the array of entries
    int i;
    for (i = 0; i < NUM_PASSWORD_ENTRIES; i++) {
        // If the entry is not empty, print it
        if (strlen(password_entries[i].name) > 0) {
            printf("%s: %s\n", password_entries[i].name, password_entries[i].password);
        }
    }
}

// Main function
int main() {
    // Add some sample password entries
    add_password_entry("John Doe", "password123");
    add_password_entry("Jane Doe", "password456");
    add_password_entry("Bob Smith", "password789");

    // Find a password entry by name
    password_entry *entry = find_password_entry("John Doe");

    // If the entry was found, print it
    if (entry != NULL) {
        printf("Found password entry for name \"%s\": %s\n", entry->name, entry->password);
    } else {
        printf("Error: No password entry found for name \"John Doe\".\n");
    }

    // Delete a password entry by name
    delete_password_entry("Jane Doe");

    // Print all password entries
    print_password_entries();

    return 0;
}