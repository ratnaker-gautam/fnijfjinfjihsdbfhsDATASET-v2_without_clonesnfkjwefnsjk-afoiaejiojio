//GEMINI-pro DATASET v1.0 Category: Password management ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASSWORD_LENGTH 100

// Define the number of passwords to store
#define NUM_PASSWORDS 10

// Declare the array of passwords
char passwords[NUM_PASSWORDS][MAX_PASSWORD_LENGTH];

// Declare the function to add a password to the array
void add_password(char *password);

// Declare the function to find a password in the array
int find_password(char *password);

// Declare the function to delete a password from the array
void delete_password(char *password);

// Declare the function to print the array of passwords
void print_passwords();

// Main function
int main() {
    // Add some passwords to the array
    add_password("password1");
    add_password("password2");
    add_password("password3");

    // Find a password in the array
    int index = find_password("password2");
    if (index != -1) {
        printf("Found password at index %d\n", index);
    } else {
        printf("Password not found\n");
    }

    // Delete a password from the array
    delete_password("password3");

    // Print the array of passwords
    print_passwords();

    return 0;
}

// Function to add a password to the array
void add_password(char *password) {
    // Check if the array is full
    if (strlen(passwords[NUM_PASSWORDS - 1]) != 0) {
        printf("Array is full\n");
        return;
    }

    // Copy the password into the array
    strcpy(passwords[NUM_PASSWORDS - 1], password);
}

// Function to find a password in the array
int find_password(char *password) {
    // Loop through the array of passwords
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        // Check if the password matches the given password
        if (strcmp(passwords[i], password) == 0) {
            // Return the index of the password
            return i;
        }
    }

    // Password not found
    return -1;
}

// Function to delete a password from the array
void delete_password(char *password) {
    // Find the index of the password
    int index = find_password(password);

    // Check if the password was found
    if (index == -1) {
        printf("Password not found\n");
        return;
    }

    // Shift the passwords after the deleted password to the left
    for (int i = index; i < NUM_PASSWORDS - 1; i++) {
        strcpy(passwords[i], passwords[i + 1]);
    }

    // Clear the last password
    memset(passwords[NUM_PASSWORDS - 1], 0, MAX_PASSWORD_LENGTH);
}

// Function to print the array of passwords
void print_passwords() {
    // Loop through the array of passwords
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        // Print the password
        printf("%s\n", passwords[i]);
    }
}