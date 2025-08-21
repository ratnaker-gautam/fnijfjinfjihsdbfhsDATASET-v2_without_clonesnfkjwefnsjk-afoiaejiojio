//GEMINI-pro DATASET v1.0 Category: Password management ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASSWORD_LENGTH 50

// Define the number of passwords to store
#define NUM_PASSWORDS 10

// Define the structure of a password entry
typedef struct {
    char username[50];
    char password[MAX_PASSWORD_LENGTH];
} password_entry;

// Define the array of password entries
password_entry passwords[NUM_PASSWORDS];

// Function to add a new password entry
void add_password(char *username, char *password) {
    // Find the first empty entry in the array
    int i;
    for (i = 0; i < NUM_PASSWORDS; i++) {
        if (passwords[i].username[0] == '\0') {
            break;
        }
    }

    // If there is no empty entry, print an error message and return
    if (i == NUM_PASSWORDS) {
        printf("Error: Password array is full.\n");
        return;
    }

    // Copy the username and password into the entry
    strcpy(passwords[i].username, username);
    strcpy(passwords[i].password, password);
}

// Function to get a password entry by username
password_entry *get_password(char *username) {
    // Find the entry with the given username
    int i;
    for (i = 0; i < NUM_PASSWORDS; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            return &passwords[i];
        }
    }

    // If there is no entry with the given username, return NULL
    return NULL;
}

// Function to print all password entries
void print_passwords() {
    // Print the header
    printf("Username\tPassword\n");

    // Print each entry
    int i;
    for (i = 0; i < NUM_PASSWORDS; i++) {
        if (passwords[i].username[0] != '\0') {
            printf("%s\t%s\n", passwords[i].username, passwords[i].password);
        }
    }
}

// Main function
int main() {
    // Add some sample password entries
    add_password("admin", "password");
    add_password("user1", "password1");
    add_password("user2", "password2");

    // Print all password entries
    print_passwords();

    // Get a password entry by username
    password_entry *password = get_password("user1");

    // If the password entry was found, print it
    if (password != NULL) {
        printf("Username: %s\n", password->username);
        printf("Password: %s\n", password->password);
    } else {
        printf("Error: Password not found.\n");
    }

    return 0;
}