//GEMINI-pro DATASET v1.0 Category: Password management ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASSWORD_LENGTH 32

// Define the number of passwords to store
#define NUM_PASSWORDS 10

// Define the structure of a password entry
struct password_entry {
    char username[32];
    char password[MAX_PASSWORD_LENGTH];
};

// Define the array of password entries
struct password_entry passwords[NUM_PASSWORDS];

// Define the function to add a password entry
void add_password_entry(char *username, char *password) {
    // Find the first empty slot in the array
    int i;
    for (i = 0; i < NUM_PASSWORDS; i++) {
        if (passwords[i].username[0] == '\0') {
            break;
        }
    }

    // If there is no empty slot, print an error message
    if (i == NUM_PASSWORDS) {
        printf("Error: Password array is full\n");
        return;
    }

    // Copy the username and password into the array
    strcpy(passwords[i].username, username);
    strcpy(passwords[i].password, password);

    // Print a success message
    printf("Password entry added successfully\n");
}

// Define the function to find a password entry
struct password_entry *find_password_entry(char *username) {
    // Iterate over the array of passwords
    int i;
    for (i = 0; i < NUM_PASSWORDS; i++) {
        // If the username matches, return the password entry
        if (strcmp(passwords[i].username, username) == 0) {
            return &passwords[i];
        }
    }

    // If the username is not found, return NULL
    return NULL;
}

// Define the function to print the password entries
void print_password_entries() {
    // Iterate over the array of passwords
    int i;
    for (i = 0; i < NUM_PASSWORDS; i++) {
        // If the username is not empty, print the password entry
        if (passwords[i].username[0] != '\0') {
            printf("%s: %s\n", passwords[i].username, passwords[i].password);
        }
    }
}

// Define the main function
int main() {
    // Add some password entries to the array
    add_password_entry("johndoe", "password1");
    add_password_entry("janedoe", "password2");
    add_password_entry("bobsmith", "password3");

    // Find a password entry by username
    struct password_entry *password_entry = find_password_entry("johndoe");

    // If the password entry was found, print it
    if (password_entry != NULL) {
        printf("Username: %s\n", password_entry->username);
        printf("Password: %s\n", password_entry->password);
    } else {
        printf("Username not found\n");
    }

    // Print all the password entries
    print_password_entries();

    return 0;
}