//GEMINI-pro DATASET v1.0 Category: Password management ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASSWORD_LENGTH 256

// Define the number of password entries
#define NUM_PASSWORDS 10

// Define the structure of a password entry
typedef struct password_entry {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} password_entry;

// Define the array of password entries
password_entry passwords[NUM_PASSWORDS];

// Function to add a new password entry
void add_password_entry(char *username, char *password) {
    // Find the first empty entry in the array
    int i;
    for (i = 0; i < NUM_PASSWORDS; i++) {
        if (passwords[i].username[0] == '\0') {
            break;
        }
    }

    // Check if the array is full
    if (i == NUM_PASSWORDS) {
        printf("Error: Password array is full\n");
        return;
    }

    // Copy the username and password into the entry
    strcpy(passwords[i].username, username);
    strcpy(passwords[i].password, password);
}

// Function to find a password entry by username
password_entry *find_password_entry(char *username) {
    // Iterate over the array and search for the username
    int i;
    for (i = 0; i < NUM_PASSWORDS; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            return &passwords[i];
        }
    }

    // Return NULL if the username was not found
    return NULL;
}

// Function to print all password entries
void print_all_password_entries() {
    // Iterate over the array and print each entry
    int i;
    for (i = 0; i < NUM_PASSWORDS; i++) {
        if (passwords[i].username[0] != '\0') {
            printf("%s: %s\n", passwords[i].username, passwords[i].password);
        }
    }
}

// Main function
int main() {
    // Add some sample password entries
    add_password_entry("John Doe", "password1");
    add_password_entry("Jane Doe", "password2");
    add_password_entry("Bob Smith", "password3");

    // Find a password entry by username
    password_entry *entry = find_password_entry("John Doe");
    if (entry != NULL) {
        printf("Found password entry for %s: %s\n", entry->username, entry->password);
    } else {
        printf("Password entry for %s not found\n", "John Doe");
    }

    // Print all password entries
    print_all_password_entries();

    return 0;
}