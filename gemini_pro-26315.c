//GEMINI-pro DATASET v1.0 Category: Password management ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store a password
typedef struct {
    char username[256];
    char password[256];
    char url[256];
} Password;

// Array to store the passwords
Password passwords[100];

// Current number of passwords stored
int numPasswords = 0;

// Function to add a new password
void addPassword(char *username, char *password, char *url) {
    // Check if the array is full
    if (numPasswords == 100) {
        printf("Error: Password array is full.\n");
        return;
    }

    // Copy the data into the array
    strcpy(passwords[numPasswords].username, username);
    strcpy(passwords[numPasswords].password, password);
    strcpy(passwords[numPasswords].url, url);

    // Increment the number of passwords
    numPasswords++;
}

// Function to find a password by username
Password* findPasswordByUsername(char *username) {
    // Loop through the array
    for (int i = 0; i < numPasswords; i++) {
        // Check if the usernames match
        if (strcmp(passwords[i].username, username) == 0) {
            // Return the password
            return &passwords[i];
        }
    }

    // Return NULL if the password was not found
    return NULL;
}

// Function to print all the passwords
void printPasswords() {
    // Loop through the array
    for (int i = 0; i < numPasswords; i++) {
        // Print the password
        printf("Username: %s\nPassword: %s\nURL: %s\n\n", passwords[i].username, passwords[i].password, passwords[i].url);
    }
}

// Main function
int main() {
    // Add some sample passwords
    addPassword("admin", "password1", "www.example.com");
    addPassword("user", "password2", "www.example2.com");

    // Find a password by username
    Password* password = findPasswordByUsername("user");

    // Print the password
    if (password != NULL) {
        printf("Username: %s\nPassword: %s\nURL: %s\n", password->username, password->password, password->url);
    } else {
        printf("Error: Password not found.\n");
    }

    // Print all the passwords
    printPasswords();

    return 0;
}