//GEMINI-pro DATASET v1.0 Category: Password management ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASSWORD_LENGTH 32

// Define the number of passwords to store
#define NUM_PASSWORDS 5

// Define the structure of a password entry
typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} password_entry;

// Define the array of password entries
password_entry passwords[NUM_PASSWORDS];

// Define the function to add a password entry
void add_password_entry(char *username, char *password) {
    // Check if the array of password entries is full
    if (passwords[NUM_PASSWORDS - 1].username[0] != '\0') {
        printf("Error: The array of password entries is full.\n");
        return;
    }

    // Copy the username and password into the array of password entries
    strcpy(passwords[NUM_PASSWORDS - 1].username, username);
    strcpy(passwords[NUM_PASSWORDS - 1].password, password);
}

// Define the function to find a password entry
password_entry *find_password_entry(char *username) {
    // Iterate over the array of password entries
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        // Check if the username matches the username of the current password entry
        if (strcmp(passwords[i].username, username) == 0) {
            // Return the current password entry
            return &passwords[i];
        }
    }

    // Return NULL if the username was not found
    return NULL;
}

// Define the function to change a password entry
void change_password_entry(char *username, char *new_password) {
    // Find the password entry for the given username
    password_entry *password_entry = find_password_entry(username);

    // Check if the password entry was found
    if (password_entry == NULL) {
        printf("Error: The password entry for the given username was not found.\n");
        return;
    }

    // Copy the new password into the password entry
    strcpy(password_entry->password, new_password);
}

// Define the function to delete a password entry
void delete_password_entry(char *username) {
    // Find the password entry for the given username
    password_entry *password_entry = find_password_entry(username);

    // Check if the password entry was found
    if (password_entry == NULL) {
        printf("Error: The password entry for the given username was not found.\n");
        return;
    }

    // Set the username and password of the password entry to empty strings
    memset(password_entry->username, '\0', sizeof(password_entry->username));
    memset(password_entry->password, '\0', sizeof(password_entry->password));
}

// Define the function to print the array of password entries
void print_passwords() {
    // Iterate over the array of password entries
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        // Check if the username of the current password entry is empty
        if (passwords[i].username[0] == '\0') {
            continue;
        }

        // Print the username and password of the current password entry
        printf("%s: %s\n", passwords[i].username, passwords[i].password);
    }
}

int main() {
    // Add some password entries to the array of password entries
    add_password_entry("admin", "password1");
    add_password_entry("user1", "password2");
    add_password_entry("user2", "password3");

    // Print the array of password entries
    print_passwords();

    // Find a password entry for a given username
    password_entry *password_entry = find_password_entry("user1");

    // Check if the password entry was found
    if (password_entry == NULL) {
        printf("Error: The password entry for the given username was not found.\n");
        return 1;
    }

    // Print the username and password of the found password entry
    printf("Username: %s\nPassword: %s\n", password_entry->username, password_entry->password);

    // Change the password of the found password entry
    change_password_entry("user1", "new_password");

    // Print the array of password entries
    print_passwords();

    // Delete the password entry for a given username
    delete_password_entry("user2");

    // Print the array of password entries
    print_passwords();

    return 0;
}