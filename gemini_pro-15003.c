//GEMINI-pro DATASET v1.0 Category: Password management ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASS_LEN 256

// Define the number of passwords to store
#define MAX_PASSWORDS 10

// Define the structure of a password entry
typedef struct password_entry {
    char username[MAX_PASS_LEN];
    char password[MAX_PASS_LEN];
} password_entry;

// Define the array of password entries
password_entry passwords[MAX_PASSWORDS];

// Define the current number of passwords stored
int num_passwords = 0;

// Function to add a new password entry
void add_password(char *username, char *password) {
    // Check if the array of passwords is full
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Password array is full.\n");
        return;
    }

    // Copy the username and password into the array
    strcpy(passwords[num_passwords].username, username);
    strcpy(passwords[num_passwords].password, password);

    // Increment the number of passwords stored
    num_passwords++;
}

// Function to find a password entry by username
password_entry *find_password(char *username) {
    // Iterate over the array of passwords
    for (int i = 0; i < num_passwords; i++) {
        // Check if the username matches the given username
        if (strcmp(passwords[i].username, username) == 0) {
            // Return the password entry
            return &passwords[i];
        }
    }

    // Return NULL if the password entry was not found
    return NULL;
}

// Function to print all password entries
void print_passwords() {
    // Iterate over the array of passwords
    for (int i = 0; i < num_passwords; i++) {
        // Print the username and password
        printf("%s: %s\n", passwords[i].username, passwords[i].password);
    }
}

// Main function
int main() {
    // Add some sample passwords
    add_password("user1", "password1");
    add_password("user2", "password2");
    add_password("user3", "password3");

    // Print all passwords
    print_passwords();

    // Find a password entry by username
    password_entry *entry = find_password("user2");
    if (entry != NULL) {
        // Print the username and password
        printf("Username: %s, Password: %s\n", entry->username, entry->password);
    } else {
        printf("Error: Password entry not found.\n");
    }

    return 0;
}