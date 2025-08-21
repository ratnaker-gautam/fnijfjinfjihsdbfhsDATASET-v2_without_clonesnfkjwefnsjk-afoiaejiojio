//GEMINI-pro DATASET v1.0 Category: Password management ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LEN 100

// Structure to store a password
typedef struct {
    char password[MAX_PASSWORD_LEN];
    char website[MAX_PASSWORD_LEN];
    char username[MAX_PASSWORD_LEN];
} Password;

// Array of passwords
Password passwords[MAX_PASSWORDS];

// Number of passwords stored
int numPasswords = 0;

// Function to add a new password
void addPassword(char *password, char *website, char *username) {
    // Check if there is space for a new password
    if (numPasswords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    // Copy the password, website, and username into the array
    strcpy(passwords[numPasswords].password, password);
    strcpy(passwords[numPasswords].website, website);
    strcpy(passwords[numPasswords].username, username);

    // Increment the number of passwords stored
    numPasswords++;
}

// Function to find a password
Password *findPassword(char *website) {
    // Iterate over the passwords
    for (int i = 0; i < numPasswords; i++) {
        // Check if the website matches
        if (strcmp(passwords[i].website, website) == 0) {
            // Return the password
            return &passwords[i];
        }
    }

    // Return NULL if the password was not found
    return NULL;
}

// Function to print all passwords
void printPasswords() {
    // Iterate over the passwords
    for (int i = 0; i < numPasswords; i++) {
        // Print the password, website, and username
        printf("%s\t%s\t%s\n", passwords[i].password, passwords[i].website, passwords[i].username);
    }
}

// Main function
int main() {
    // Add some sample passwords
    addPassword("password1", "website1", "username1");
    addPassword("password2", "website2", "username2");
    addPassword("password3", "website3", "username3");

    // Print all passwords
    printPasswords();

    // Find a password
    Password *password = findPassword("website2");

    // Print the found password
    printf("Found password: %s\n", password->password);

    return 0;
}