//GEMINI-pro DATASET v1.0 Category: Password management ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASSWORD_LENGTH 256

// Define the number of passwords to store
#define NUM_PASSWORDS 10

// Define the structure of a password
typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} password;

// Define the array of passwords
password passwords[NUM_PASSWORDS];

// Function to add a password to the array
void add_password(char *username, char *password) {
    // Check if the array is full
    if (passwords[NUM_PASSWORDS - 1].username[0] != '\0') {
        printf("Error: The password array is full.\n");
        return;
    }

    // Copy the username and password into the array
    strcpy(passwords[NUM_PASSWORDS - 1].username, username);
    strcpy(passwords[NUM_PASSWORDS - 1].password, password);
}

// Function to find a password in the array
int find_password(char *username) {
    // Iterate over the array
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        // Check if the username matches
        if (strcmp(passwords[i].username, username) == 0) {
            // Return the index of the password
            return i;
        }
    }

    // Return -1 if the password was not found
    return -1;
}

// Function to delete a password from the array
void delete_password(char *username) {
    // Find the password in the array
    int index = find_password(username);

    // Check if the password was found
    if (index == -1) {
        printf("Error: The password was not found.\n");
        return;
    }

    // Move all the passwords after the deleted password down one index
    for (int i = index; i < NUM_PASSWORDS - 1; i++) {
        passwords[i] = passwords[i + 1];
    }

    // Clear the last password in the array
    memset(&passwords[NUM_PASSWORDS - 1], 0, sizeof(password));
}

// Function to print the passwords in the array
void print_passwords() {
    // Iterate over the array
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        // Check if the password is empty
        if (passwords[i].username[0] == '\0') {
            // Skip the empty password
            continue;
        }

        // Print the username and password
        printf("%s: %s\n", passwords[i].username, passwords[i].password);
    }
}

// Main function
int main() {
    // Add some passwords to the array
    add_password("user1", "password1");
    add_password("user2", "password2");
    add_password("user3", "password3");

    // Print the passwords in the array
    print_passwords();

    // Delete a password from the array
    delete_password("user2");

    // Print the passwords in the array
    print_passwords();

    return 0;
}