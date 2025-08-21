//GEMINI-pro DATASET v1.0 Category: Password management ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum password length
#define MAX_PASSWORD_LENGTH 256

// Define the number of password entries
#define NUM_ENTRIES 5

// Define the password entry structure
typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} password_entry;

// Define the password database
password_entry password_database[NUM_ENTRIES];

// Define the current user index
int current_user_index = -1;

// Function to add a password entry
void add_password(char *username, char *password) {
    // Check if the password database is full
    if (current_user_index >= NUM_ENTRIES) {
        printf("Error: Password database is full.\n");
        return;
    }

    // Increment the current user index
    current_user_index++;

    // Copy the username and password into the password database
    strcpy(password_database[current_user_index].username, username);
    strcpy(password_database[current_user_index].password, password);

    // Print a success message
    printf("Password added successfully.\n");
}

// Function to get a password entry
password_entry *get_password(char *username) {
    // Iterate over the password database
    for (int i = 0; i <= current_user_index; i++) {
        // Check if the username matches
        if (strcmp(password_database[i].username, username) == 0) {
            // Return the password entry
            return &password_database[i];
        }
    }

    // Return NULL if the username was not found
    return NULL;
}

// Function to change a password
void change_password(char *username, char *new_password) {
    // Get the password entry
    password_entry *password_entry = get_password(username);

    // Check if the password entry was found
    if (password_entry == NULL) {
        printf("Error: Password entry not found.\n");
        return;
    }

    // Copy the new password into the password database
    strcpy(password_entry->password, new_password);

    // Print a success message
    printf("Password changed successfully.\n");
}

// Function to delete a password entry
void delete_password(char *username) {
    // Get the password entry
    password_entry *password_entry = get_password(username);

    // Check if the password entry was found
    if (password_entry == NULL) {
        printf("Error: Password entry not found.\n");
        return;
    }

    // Shift the remaining password entries down
    for (int i = current_user_index; i > password_entry - password_database; i--) {
        password_database[i] = password_database[i - 1];
    }

    // Decrement the current user index
    current_user_index--;

    // Print a success message
    printf("Password deleted successfully.\n");
}

// Function to print the password database
void print_password_database() {
    // Iterate over the password database
    for (int i = 0; i <= current_user_index; i++) {
        // Print the username and password
        printf("%s: %s\n", password_database[i].username, password_database[i].password);
    }
}

// Main function
int main() {
    // Add some password entries to the database
    add_password("admin", "password1");
    add_password("user1", "password2");
    add_password("user2", "password3");

    // Print the password database
    print_password_database();

    // Change the password for the user "user1"
    change_password("user1", "newpassword1");

    // Print the password database
    print_password_database();

    // Delete the password entry for the user "user2"
    delete_password("user2");

    // Print the password database
    print_password_database();

    return 0;
}