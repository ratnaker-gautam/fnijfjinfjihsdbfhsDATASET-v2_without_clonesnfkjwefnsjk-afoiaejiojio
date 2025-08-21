//GEMINI-pro DATASET v1.0 Category: Password management ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <pwd.h>
#include <grp.h>
#include <errno.h>

// Define the maximum length of a password.
#define MAX_PASSWORD_LENGTH 256

// Define the number of password slots.
#define NUM_PASSWORD_SLOTS 10

// Define the structure of a password slot.
typedef struct {
    char *website;
    char *username;
    char *password;
} password_slot;

// Define the global array of password slots.
password_slot password_slots[NUM_PASSWORD_SLOTS];

// Function to generate a random password.
char *generate_password(int length) {
    char *password = malloc(length + 1);
    if (password == NULL) {
        return NULL;
    }

    // Seed the random number generator.
    srand(time(NULL));

    // Generate a random password.
    for (int i = 0; i < length; i++) {
        password[i] = (rand() % 94) + 33;
    }

    // Terminate the password with a null character.
    password[length] = '\0';

    return password;
}

// Function to add a password to the global array.
int add_password(char *website, char *username, char *password) {
    // Find an empty slot in the global array.
    for (int i = 0; i < NUM_PASSWORD_SLOTS; i++) {
        if (password_slots[i].website == NULL) {
            // Allocate memory for the website, username, and password.
            password_slots[i].website = malloc(strlen(website) + 1);
            password_slots[i].username = malloc(strlen(username) + 1);
            password_slots[i].password = malloc(strlen(password) + 1);
            if (password_slots[i].website == NULL || password_slots[i].username == NULL || password_slots[i].password == NULL) {
                return -1;
            }

            // Copy the website, username, and password into the slot.
            strcpy(password_slots[i].website, website);
            strcpy(password_slots[i].username, username);
            strcpy(password_slots[i].password, password);

            return 0;
        }
    }

    // No empty slots were found.
    return -1;
}

// Function to find a password in the global array.
char *find_password(char *website) {
    // Find the slot in the global array that contains the website.
    for (int i = 0; i < NUM_PASSWORD_SLOTS; i++) {
        if (password_slots[i].website != NULL && strcmp(password_slots[i].website, website) == 0) {
            return password_slots[i].password;
        }
    }

    // The password was not found.
    return NULL;
}

// Function to delete a password from the global array.
int delete_password(char *website) {
    // Find the slot in the global array that contains the website.
    for (int i = 0; i < NUM_PASSWORD_SLOTS; i++) {
        if (password_slots[i].website != NULL && strcmp(password_slots[i].website, website) == 0) {
            // Free the memory for the website, username, and password.
            free(password_slots[i].website);
            free(password_slots[i].username);
            free(password_slots[i].password);

            // Clear the slot.
            password_slots[i].website = NULL;
            password_slots[i].username = NULL;
            password_slots[i].password = NULL;

            return 0;
        }
    }

    // The password was not found.
    return -1;
}

// Function to print the global array of passwords.
void print_passwords() {
    for (int i = 0; i < NUM_PASSWORD_SLOTS; i++) {
        if (password_slots[i].website != NULL) {
            printf("%s: %s: %s\n", password_slots[i].website, password_slots[i].username, password_slots[i].password);
        }
    }
}

// Main function.
int main() {
    // Add a few passwords to the global array.
    add_password("google.com", "johndoe", "password123");
    add_password("facebook.com", "janedoe", "password456");
    add_password("amazon.com", "johndoe", "password789");

    // Print the global array of passwords.
    print_passwords();

    // Find a password in the global array.
    char *password = find_password("google.com");
    if (password != NULL) {
        printf("The password for google.com is: %s\n", password);
    } else {
        printf("The password for google.com was not found.\n");
    }

    // Delete a password from the global array.
    delete_password("facebook.com");

    // Print the global array of passwords.
    print_passwords();

    return 0;
}