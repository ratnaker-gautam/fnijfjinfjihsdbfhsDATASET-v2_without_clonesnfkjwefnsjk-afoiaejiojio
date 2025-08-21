//GEMINI-pro DATASET v1.0 Category: Password management ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASSWORD_LENGTH 256

// Define the number of passwords to store
#define NUM_PASSWORDS 10

// Define the structure of a password entry
typedef struct password_entry {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} password_entry;

// Define the global array of password entries
password_entry password_database[NUM_PASSWORDS];

// Function to add a new password entry to the database
void add_password(char *username, char *password) {
    // Find the first empty slot in the database
    int i;
    for (i = 0; i < NUM_PASSWORDS; i++) {
        if (strlen(password_database[i].username) == 0) {
            break;
        }
    }

    // If there are no empty slots, return an error
    if (i == NUM_PASSWORDS) {
        printf("Error: Password database is full\n");
        return;
    }

    // Copy the username and password into the database
    strcpy(password_database[i].username, username);
    strcpy(password_database[i].password, password);
}

// Function to find a password entry in the database
password_entry *find_password(char *username) {
    // Iterate over the database and compare the usernames
    int i;
    for (i = 0; i < NUM_PASSWORDS; i++) {
        if (strcmp(password_database[i].username, username) == 0) {
            return &password_database[i];
        }
    }

    // If the username is not found, return NULL
    return NULL;
}

// Function to print the password database
void print_password_database() {
    // Iterate over the database and print the usernames and passwords
    int i;
    for (i = 0; i < NUM_PASSWORDS; i++) {
        printf("%s: %s\n", password_database[i].username, password_database[i].password);
    }
}

// Main function
int main() {
    // Add some sample passwords to the database
    add_password("user1", "password1");
    add_password("user2", "password2");
    add_password("user3", "password3");

    // Print the password database
    print_password_database();

    // Find a password entry in the database
    password_entry *password_entry = find_password("user2");

    // If the password entry was found, print it
    if (password_entry != NULL) {
        printf("Found password entry:\n");
        printf("Username: %s\n", password_entry->username);
        printf("Password: %s\n", password_entry->password);
    } else {
        printf("Password entry not found\n");
    }

    return 0;
}