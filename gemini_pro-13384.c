//GEMINI-pro DATASET v1.0 Category: Password management ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASSWORD_LENGTH 256

// Define the number of passwords to store
#define NUM_PASSWORDS 10

// Define the structure of a password entry
typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} password_entry;

// Define the array of password entries
password_entry passwords[NUM_PASSWORDS];

// Define the function to add a new password entry
void add_password(char *username, char *password) {
    // Find the first empty slot in the array
    int i;
    for (i = 0; i < NUM_PASSWORDS; i++) {
        if (passwords[i].username[0] == '\0') {
            break;
        }
    }

    // If there is no empty slot, print an error message and return
    if (i == NUM_PASSWORDS) {
        printf("Error: Password array is full.\n");
        return;
    }

    // Copy the username and password into the array
    strcpy(passwords[i].username, username);
    strcpy(passwords[i].password, password);
}

// Define the function to get a password entry
char *get_password(char *username) {
    // Find the password entry for the given username
    int i;
    for (i = 0; i < NUM_PASSWORDS; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            break;
        }
    }

    // If the password entry was not found, print an error message and return NULL
    if (i == NUM_PASSWORDS) {
        printf("Error: Password entry not found.\n");
        return NULL;
    }

    // Return the password
    return passwords[i].password;
}

// Define the function to delete a password entry
void delete_password(char *username) {
    // Find the password entry for the given username
    int i;
    for (i = 0; i < NUM_PASSWORDS; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            break;
        }
    }

    // If the password entry was not found, print an error message and return
    if (i == NUM_PASSWORDS) {
        printf("Error: Password entry not found.\n");
        return;
    }

    // Clear the username and password
    memset(passwords[i].username, 0, MAX_PASSWORD_LENGTH);
    memset(passwords[i].password, 0, MAX_PASSWORD_LENGTH);
}

// Define the main function
int main() {
    // Add some sample password entries
    add_password("john", "password1");
    add_password("mary", "password2");
    add_password("bob", "password3");

    // Get and print the password for the user "john"
    char *password = get_password("john");
    printf("Password for user \"john\": %s\n", password);

    // Delete the password entry for the user "mary"
    delete_password("mary");

    // Print the number of password entries in the array
    int num_passwords = 0;
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        if (passwords[i].username[0] != '\0') {
            num_passwords++;
        }
    }
    printf("Number of password entries: %d\n", num_passwords);

    return 0;
}