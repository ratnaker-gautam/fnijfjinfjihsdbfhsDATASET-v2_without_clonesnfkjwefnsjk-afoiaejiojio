//GEMINI-pro DATASET v1.0 Category: Password management ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASSWORD_LENGTH 256

// Define the number of passwords to store
#define NUM_PASSWORDS 10

// Define the structure of a password entry
typedef struct {
    char website[MAX_PASSWORD_LENGTH];
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} PasswordEntry;

// Declare the array of password entries
PasswordEntry passwords[NUM_PASSWORDS];

// Declare the current number of password entries
int numPasswords = 0;

// Function to add a new password entry to the array
void addPassword(char *website, char *username, char *password) {
    // Check if the array is full
    if (numPasswords >= NUM_PASSWORDS) {
        printf("Error: The password array is full.\n");
        return;
    }

    // Copy the website, username, and password into the new entry
    strcpy(passwords[numPasswords].website, website);
    strcpy(passwords[numPasswords].username, username);
    strcpy(passwords[numPasswords].password, password);

    // Increment the number of password entries
    numPasswords++;
}

// Function to find a password entry by website
PasswordEntry *findPassword(char *website) {
    // Iterate over the array of password entries
    for (int i = 0; i < numPasswords; i++) {
        // Check if the website matches the search term
        if (strcmp(passwords[i].website, website) == 0) {
            // Return the password entry
            return &passwords[i];
        }
    }

    // Return NULL if the website was not found
    return NULL;
}

// Function to print all the password entries
void printPasswords() {
    // Iterate over the array of password entries
    for (int i = 0; i < numPasswords; i++) {
        // Print the website, username, and password
        printf("%s %s %s\n", passwords[i].website, passwords[i].username, passwords[i].password);
    }
}

// Function to clear all the password entries
void clearPasswords() {
    // Iterate over the array of password entries
    for (int i = 0; i < numPasswords; i++) {
        // Clear the website, username, and password
        memset(passwords[i].website, 0, MAX_PASSWORD_LENGTH);
        memset(passwords[i].username, 0, MAX_PASSWORD_LENGTH);
        memset(passwords[i].password, 0, MAX_PASSWORD_LENGTH);
    }

    // Reset the number of password entries
    numPasswords = 0;
}

// Function to generate a random password
char *generatePassword() {
    // Define the characters that can be used in the password
    char characters[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()";

    // Get the length of the password
    int length = rand() % 16 + 8;

    // Allocate memory for the password
    char *password = malloc(length + 1);

    // Generate the password
    for (int i = 0; i < length; i++) {
        password[i] = characters[rand() % sizeof(characters)];
    }

    // Terminate the password with a null character
    password[length] = '\0';

    // Return the password
    return password;
}

// Main function
int main() {
    // Add some sample passwords to the array
    addPassword("www.google.com", "jdoe", "password123");
    addPassword("www.facebook.com", "janedoe", "password456");
    addPassword("www.amazon.com", "johndoe", "password789");

    // Print the password entries
    printPasswords();

    // Find a password entry by website
    PasswordEntry *passwordEntry = findPassword("www.facebook.com");

    // Print the password entry
    printf("Website: %s\n", passwordEntry->website);
    printf("Username: %s\n", passwordEntry->username);
    printf("Password: %s\n", passwordEntry->password);

    // Generate a new password
    char *newPassword = generatePassword();

    // Update the password entry
    strcpy(passwordEntry->password, newPassword);

    // Print the updated password entry
    printf("Updated password: %s\n", passwordEntry->password);

    // Clear all the password entries
    clearPasswords();

    // Print the password entries
    printPasswords();

    return 0;
}