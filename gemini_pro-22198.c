//GEMINI-pro DATASET v1.0 Category: Password management ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Database of passwords
struct password {
    char username[20];
    char password[20];
};

// Array of passwords
struct password passwords[100];

// Number of passwords
int num_passwords = 0;

// Function to add a password to the database
void add_password(char *username, char *password) {
    // Check if the username already exists
    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            printf("Error: Username already exists\n");
            return;
        }
    }

    // Add the new password to the database
    strcpy(passwords[num_passwords].username, username);
    strcpy(passwords[num_passwords].password, password);
    num_passwords++;
}

// Function to get a password from the database
char *get_password(char *username) {
    // Check if the username exists
    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            return passwords[i].password;
        }
    }

    // Return NULL if the username does not exist
    return NULL;
}

// Function to print the database of passwords
void print_passwords() {
    for (int i = 0; i < num_passwords; i++) {
        printf("Username: %s\n", passwords[i].username);
        printf("Password: %s\n\n", passwords[i].password);
    }
}

// Main function
int main() {
    // Add some passwords to the database
    add_password("user1", "password1");
    add_password("user2", "password2");
    add_password("user3", "password3");

    // Print the database of passwords
    print_passwords();

    // Get a password from the database
    char *password = get_password("user2");

    // Print the password
    printf("Password for user2: %s\n", password);

    return 0;
}