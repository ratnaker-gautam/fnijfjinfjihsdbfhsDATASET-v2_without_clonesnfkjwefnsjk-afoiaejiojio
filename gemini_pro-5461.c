//GEMINI-pro DATASET v1.0 Category: Password management ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PASSWORDS 100

// Define the password structure
typedef struct password {
    char *name;
    char *password;
} password;

// Create an array of passwords
password passwords[MAX_PASSWORDS];

// Get the current number of passwords
int get_num_passwords() {
    int num_passwords = 0;
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].name != NULL) {
            num_passwords++;
        }
    }
    return num_passwords;
}

// Add a new password to the array
void add_password(char *name, char *password) {
    if (get_num_passwords() >= MAX_PASSWORDS) {
        printf("Error: Password array is full.\n");
        return;
    }

    int i = 0;
    while (passwords[i].name != NULL) {
        i++;
    }

    passwords[i].name = malloc(strlen(name) + 1);
    strcpy(passwords[i].name, name);

    passwords[i].password = malloc(strlen(password) + 1);
    strcpy(passwords[i].password, password);
}

// Get a password from the array by name
char *get_password(char *name) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i].name, name) == 0) {
            return passwords[i].password;
        }
    }

    return NULL;
}

// Delete a password from the array by name
void delete_password(char *name) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i].name, name) == 0) {
            free(passwords[i].name);
            free(passwords[i].password);
            passwords[i].name = NULL;
            passwords[i].password = NULL;
            return;
        }
    }
}

// Print the passwords in the array
void print_passwords() {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].name != NULL) {
            printf("%s: %s\n", passwords[i].name, passwords[i].password);
        }
    }
}

// Main function
int main() {
    // Add some passwords to the array
    add_password("facebook", "mypassword1");
    add_password("google", "mypassword2");
    add_password("twitter", "mypassword3");

    // Print the passwords
    print_passwords();

    // Get a password by name
    char *password = get_password("google");
    printf("Password for google: %s\n", password);

    // Delete a password by name
    delete_password("twitter");

    // Print the passwords again
    print_passwords();

    return 0;
}