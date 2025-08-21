//GEMINI-pro DATASET v1.0 Category: Password management ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASSWORD_LENGTH 256

// Define the number of password entries
#define NUM_ENTRIES 10

// Define the structure of a password entry
typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} password_entry;

// Define the password database
password_entry password_database[NUM_ENTRIES];

// Function to add a new password entry to the database
void add_password_entry(char *username, char *password) {
    // Find an empty entry in the database
    int i;
    for (i = 0; i < NUM_ENTRIES; i++) {
        if (password_database[i].username[0] == '\0') {
            break;
        }
    }

    // If there is no empty entry, return an error
    if (i == NUM_ENTRIES) {
        printf("Error: Password database is full.\n");
        return;
    }

    // Copy the username and password into the database
    strcpy(password_database[i].username, username);
    strcpy(password_database[i].password, password);

    // Print a success message
    printf("Password entry added successfully.\n");
}

// Function to find a password entry in the database
password_entry *find_password_entry(char *username) {
    // Iterate through the database and search for the username
    int i;
    for (i = 0; i < NUM_ENTRIES; i++) {
        if (strcmp(password_database[i].username, username) == 0) {
            return &password_database[i];
        }
    }

    // If the username is not found, return NULL
    return NULL;
}

// Function to delete a password entry from the database
void delete_password_entry(char *username) {
    // Find the password entry in the database
    password_entry *entry = find_password_entry(username);

    // If the entry is not found, return an error
    if (entry == NULL) {
        printf("Error: Password entry not found.\n");
        return;
    }

    // Delete the entry from the database
    memset(entry, 0, sizeof(password_entry));

    // Print a success message
    printf("Password entry deleted successfully.\n");
}

// Function to print the password database
void print_password_database() {
    // Iterate through the database and print each entry
    int i;
    for (i = 0; i < NUM_ENTRIES; i++) {
        if (password_database[i].username[0] != '\0') {
            printf("%s: %s\n", password_database[i].username, password_database[i].password);
        }
    }
}

// Main function
int main() {
    // Add some sample password entries to the database
    add_password_entry("alice", "password1");
    add_password_entry("bob", "password2");
    add_password_entry("charlie", "password3");

    // Print the password database
    print_password_database();

    // Find the password entry for the user "bob"
    password_entry *entry = find_password_entry("bob");
    
    // If the entry is not found, print an error
    if (entry == NULL) {
        printf("Error: Password entry not found.\n");
        return 1;
    }

    // Print the password for the user "bob"
    printf("Password for %s: %s\n", entry->username, entry->password);

    // Delete the password entry for the user "charlie"
    delete_password_entry("charlie");

    // Print the password database
    print_password_database();

    return 0;
}