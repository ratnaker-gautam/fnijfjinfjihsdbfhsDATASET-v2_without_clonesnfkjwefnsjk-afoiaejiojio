//GEMINI-pro DATASET v1.0 Category: Password management ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PASSWORD_LENGTH 256

// Define the number of passwords to store
#define MAX_PASSWORDS 10

// Define the structure of a password entry
typedef struct password_entry {
    char website[MAX_PASSWORD_LENGTH];
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} password_entry;

// Define the array of password entries
password_entry passwords[MAX_PASSWORDS];

// Define the current number of passwords stored
int num_passwords = 0;

// Function to add a new password entry
void add_password(char *website, char *username, char *password) {
    // Check if the array of password entries is full
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: The array of password entries is full.\n");
        return;
    }

    // Copy the website, username, and password into the new password entry
    strcpy(passwords[num_passwords].website, website);
    strcpy(passwords[num_passwords].username, username);
    strcpy(passwords[num_passwords].password, password);

    // Increment the current number of passwords stored
    num_passwords++;
}

// Function to get a password entry by website
password_entry *get_password(char *website) {
    // Iterate over the array of password entries
    for (int i = 0; i < num_passwords; i++) {
        // Check if the website matches the website of the password entry
        if (strcmp(passwords[i].website, website) == 0) {
            // Return the password entry
            return &passwords[i];
        }
    }

    // Return NULL if the website was not found
    return NULL;
}

// Function to print all password entries
void print_passwords() {
    // Iterate over the array of password entries
    for (int i = 0; i < num_passwords; i++) {
        // Print the website, username, and password
        printf("Website: %s\n", passwords[i].website);
        printf("Username: %s\n", passwords[i].username);
        printf("Password: %s\n", passwords[i].password);
        printf("\n");
    }
}

// Main function
int main() {
    // Add some sample password entries
    add_password("www.google.com", "john.doe", "password123");
    add_password("www.facebook.com", "jane.doe", "password456");
    add_password("www.amazon.com", "bob.smith", "password789");

    // Get a password entry by website
    password_entry *password = get_password("www.google.com");

    // Print the password entry
    printf("Website: %s\n", password->website);
    printf("Username: %s\n", password->username);
    printf("Password: %s\n", password->password);

    // Print all password entries
    print_passwords();

    return 0;
}