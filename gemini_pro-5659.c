//GEMINI-pro DATASET v1.0 Category: Password management ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum password length
#define MAX_PASSWORD_LENGTH 100

// Define the number of passwords to store
#define NUM_PASSWORDS 10

// Define the structure of a password
typedef struct password {
    char name[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} password_t;

// Define the array of passwords
password_t passwords[NUM_PASSWORDS];

// Define the current number of passwords
int num_passwords = 0;

// Function to add a new password
void add_password(char *name, char *password) {
    // Check if the array of passwords is full
    if (num_passwords == NUM_PASSWORDS) {
        printf("Error: The array of passwords is full.\n");
        return;
    }

    // Copy the name and password into the array
    strcpy(passwords[num_passwords].name, name);
    strcpy(passwords[num_passwords].password, password);

    // Increment the number of passwords
    num_passwords++;
}

// Function to get a password
char *get_password(char *name) {
    // Iterate over the array of passwords
    for (int i = 0; i < num_passwords; i++) {
        // Check if the name matches the given name
        if (strcmp(passwords[i].name, name) == 0) {
            // Return the password
            return passwords[i].password;
        }
    }

    // Return NULL if the password was not found
    return NULL;
}

// Function to delete a password
void delete_password(char *name) {
    // Iterate over the array of passwords
    for (int i = 0; i < num_passwords; i++) {
        // Check if the name matches the given name
        if (strcmp(passwords[i].name, name) == 0) {
            // Shift the remaining passwords down one
            for (int j = i + 1; j < num_passwords; j++) {
                passwords[j - 1] = passwords[j];
            }

            // Decrement the number of passwords
            num_passwords--;

            // Return
            return;
        }
    }

    // Print an error message if the password was not found
    printf("Error: The password was not found.\n");
}

// Function to print the list of passwords
void print_passwords() {
    // Iterate over the array of passwords
    for (int i = 0; i < num_passwords; i++) {
        // Print the name and password
        printf("%s: %s\n", passwords[i].name, passwords[i].password);
    }
}

// Main function
int main() {
    // Add some passwords to the array
    add_password("Google", "password1");
    add_password("Facebook", "password2");
    add_password("Twitter", "password3");
    add_password("Amazon", "password4");
    add_password("Apple", "password5");

    // Get a password
    char *password = get_password("Google");

    // Print the password
    printf("The password for Google is: %s\n", password);

    // Delete a password
    delete_password("Twitter");

    // Print the list of passwords
    print_passwords();

    return 0;
}