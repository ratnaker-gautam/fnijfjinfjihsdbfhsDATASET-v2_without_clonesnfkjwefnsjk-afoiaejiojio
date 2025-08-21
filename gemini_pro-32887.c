//GEMINI-pro DATASET v1.0 Category: Password management ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASSWORD_LENGTH 256

// Define the structure of a password entry
typedef struct {
    char website[MAX_PASSWORD_LENGTH];
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} PasswordEntry;

// Define the maximum number of password entries
#define MAX_PASSWORD_ENTRIES 100

// Define the array of password entries
PasswordEntry passwordEntries[MAX_PASSWORD_ENTRIES];

// Get the current number of password entries
int numPasswordEntries = 0;

// Add a new password entry
void addPasswordEntry(char *website, char *username, char *password) {
    // Check if the array of password entries is full
    if (numPasswordEntries >= MAX_PASSWORD_ENTRIES) {
        printf("Error: The array of password entries is full.\n");
        return;
    }

    // Copy the website, username, and password into the array of password entries
    strcpy(passwordEntries[numPasswordEntries].website, website);
    strcpy(passwordEntries[numPasswordEntries].username, username);
    strcpy(passwordEntries[numPasswordEntries].password, password);

    // Increment the number of password entries
    numPasswordEntries++;
}

// Find a password entry by website
PasswordEntry *findPasswordEntryByWebsite(char *website) {
    // Iterate over the array of password entries
    for (int i = 0; i < numPasswordEntries; i++) {
        // Check if the website matches the website of the password entry
        if (strcmp(passwordEntries[i].website, website) == 0) {
            // Return the password entry
            return &passwordEntries[i];
        }
    }

    // Return NULL if the password entry was not found
    return NULL;
}

// Print all password entries
void printAllPasswordEntries() {
    // Iterate over the array of password entries
    for (int i = 0; i < numPasswordEntries; i++) {
        // Print the website, username, and password of the password entry
        printf("%s %s %s\n", passwordEntries[i].website, passwordEntries[i].username, passwordEntries[i].password);
    }
}

// Get a password from the user
char *getPassword() {
    // Allocate memory for the password
    char *password = malloc(MAX_PASSWORD_LENGTH);

    // Get the password from the user
    printf("Enter your password: ");
    scanf("%s", password);

    // Return the password
    return password;
}

// Main function
int main() {
    // Add some sample password entries
    addPasswordEntry("www.google.com", "username", "password");
    addPasswordEntry("www.facebook.com", "username", "password");
    addPasswordEntry("www.twitter.com", "username", "password");

    // Print all password entries
    printAllPasswordEntries();

    // Get a website from the user
    char website[MAX_PASSWORD_LENGTH];
    printf("Enter the website you want to get the password for: ");
    scanf("%s", website);

    // Find the password entry by website
    PasswordEntry *passwordEntry = findPasswordEntryByWebsite(website);

    // Check if the password entry was found
    if (passwordEntry == NULL) {
        printf("Error: The password entry was not found.\n");
        return 1;
    }

    // Get the password from the user
    char *password = getPassword();

    // Check if the password is correct
    if (strcmp(passwordEntry->password, password) == 0) {
        // Print the password
        printf("The password is: %s\n", passwordEntry->password);
    } else {
        // Print an error message
        printf("Error: The password is incorrect.\n");
    }

    // Free the memory allocated for the password
    free(password);

    return 0;
}