//GEMINI-pro DATASET v1.0 Category: Password management ; Style: synchronous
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
} Password;

// Define the array of passwords
Password passwords[NUM_PASSWORDS];

// Define the current index of the password
int currentPasswordIndex = 0;

// Function to add a password
void addPassword(char *username, char *password) {
    // Check if the array of passwords is full
    if (currentPasswordIndex >= NUM_PASSWORDS) {
        printf("Error: The array of passwords is full.\n");
        return;
    }

    // Copy the username and password into the array
    strcpy(passwords[currentPasswordIndex].username, username);
    strcpy(passwords[currentPasswordIndex].password, password);

    // Increment the current index of the password
    currentPasswordIndex++;
}

// Function to find a password
Password *findPassword(char *username) {
    // Iterate over the array of passwords
    for (int i = 0; i < currentPasswordIndex; i++) {
        // Check if the username matches the one in the array
        if (strcmp(passwords[i].username, username) == 0) {
            // Return the password
            return &passwords[i];
        }
    }

    // Return NULL if the password was not found
    return NULL;
}

// Function to delete a password
void deletePassword(char *username) {
    // Find the password
    Password *password = findPassword(username);

    // Check if the password was found
    if (password == NULL) {
        printf("Error: The password was not found.\n");
        return;
    }

    // Delete the password
    for (int i = 0; i < currentPasswordIndex; i++) {
        if (&passwords[i] == password) {
            for (int j = i; j < currentPasswordIndex - 1; j++) {
                passwords[j] = passwords[j + 1];
            }
            currentPasswordIndex--;
            break;
        }
    }
}

// Function to print the passwords
void printPasswords() {
    // Iterate over the array of passwords
    for (int i = 0; i < currentPasswordIndex; i++) {
        // Print the username and password
        printf("%s: %s\n", passwords[i].username, passwords[i].password);
    }
}

// Main function
int main() {
    // Add some passwords
    addPassword("user1", "password1");
    addPassword("user2", "password2");
    addPassword("user3", "password3");

    // Find a password
    Password *password = findPassword("user2");

    // Print the password
    printf("The password for user2 is: %s\n", password->password);

    // Delete a password
    deletePassword("user3");

    // Print the passwords
    printPasswords();

    return 0;
}