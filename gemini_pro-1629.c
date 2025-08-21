//GEMINI-pro DATASET v1.0 Category: Password management ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASSWORD_LENGTH 20

// Define the maximum number of passwords to store
#define MAX_PASSWORDS 10

// Define the structure of a password
typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} Password;

// Define the array of passwords
Password passwords[MAX_PASSWORDS];

// Define the current number of passwords
int numPasswords = 0;

// Function to add a new password to the array
void addPassword(const char *username, const char *password) {
    // Check if the array is full
    if (numPasswords == MAX_PASSWORDS) {
        printf("Error: The array of passwords is full.\n");
        return;
    }

    // Copy the username and password into the array
    strcpy(passwords[numPasswords].username, username);
    strcpy(passwords[numPasswords].password, password);

    // Increment the number of passwords
    numPasswords++;
}

// Function to find a password in the array
Password *findPassword(const char *username) {
    // Iterate over the array of passwords
    for (int i = 0; i < numPasswords; i++) {
        // Check if the username matches
        if (strcmp(passwords[i].username, username) == 0) {
            // Return the password
            return &passwords[i];
        }
    }

    // Return NULL if the password was not found
    return NULL;
}

// Function to delete a password from the array
void deletePassword(const char *username) {
    // Find the password in the array
    Password *password = findPassword(username);

    // Check if the password was found
    if (password == NULL) {
        printf("Error: The password was not found.\n");
        return;
    }

    // Delete the password from the array
    for (int i = password - passwords; i < numPasswords - 1; i++) {
        passwords[i] = passwords[i + 1];
    }

    // Decrement the number of passwords
    numPasswords--;
}

// Function to print the array of passwords
void printPasswords() {
    // Iterate over the array of passwords
    for (int i = 0; i < numPasswords; i++) {
        // Print the username and password
        printf("%s: %s\n", passwords[i].username, passwords[i].password);
    }
}

// Main function
int main() {
    // Add some passwords to the array
    addPassword("test", "password1");
    addPassword("admin", "password2");
    addPassword("user", "password3");

    // Print the array of passwords
    printPasswords();

    // Find a password in the array
    Password *password = findPassword("admin");

    // Print the found password
    if (password != NULL) {
        printf("Found password: %s\n", password->password);
    } else {
        printf("Password not found.\n");
    }

    // Delete a password from the array
    deletePassword("user");

    // Print the array of passwords
    printPasswords();

    return 0;
}