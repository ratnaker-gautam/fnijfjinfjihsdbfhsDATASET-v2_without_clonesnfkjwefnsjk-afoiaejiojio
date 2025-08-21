//GEMINI-pro DATASET v1.0 Category: Password management ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100

typedef struct {
    char username[256];
    char password[256];
} PasswordEntry;

// Database of passwords
PasswordEntry passwords[MAX_PASSWORDS];

// Number of passwords in the database
int numPasswords = 0;

// Function to add a new password to the database
void addPassword(char *username, char *password) {
    if (numPasswords >= MAX_PASSWORDS) {
        printf("Error: Password database is full.\n");
        return;
    }

    strcpy(passwords[numPasswords].username, username);
    strcpy(passwords[numPasswords].password, password);
    numPasswords++;
}

// Function to get a password from the database
char *getPassword(char *username) {
    for (int i = 0; i < numPasswords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            return passwords[i].password;
        }
    }

    return NULL;
}

// Function to print all passwords in the database
void printPasswords() {
    for (int i = 0; i < numPasswords; i++) {
        printf("%s: %s\n", passwords[i].username, passwords[i].password);
    }
}

// Main function
int main() {
    // Add some passwords to the database
    addPassword("admin", "password123");
    addPassword("user1", "password456");
    addPassword("user2", "password789");

    // Print all passwords in the database
    printPasswords();

    return 0;
}