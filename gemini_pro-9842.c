//GEMINI-pro DATASET v1.0 Category: Password management ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Password structure
typedef struct {
    char username[32];
    char password[32];
    char website[64];
} Password;

// Array of passwords
Password passwords[100];

// Number of passwords
int numPasswords = 0;

// Function to add a password
void addPassword(char *username, char *password, char *website) {
    strcpy(passwords[numPasswords].username, username);
    strcpy(passwords[numPasswords].password, password);
    strcpy(passwords[numPasswords].website, website);
    numPasswords++;
}

// Function to find a password
Password *findPassword(char *username, char *website) {
    for (int i = 0; i < numPasswords; i++) {
        if (strcmp(passwords[i].username, username) == 0 && strcmp(passwords[i].website, website) == 0) {
            return &passwords[i];
        }
    }
    return NULL;
}

// Function to print all passwords
void printPasswords() {
    for (int i = 0; i < numPasswords; i++) {
        printf("%s %s %s\n", passwords[i].username, passwords[i].password, passwords[i].website);
    }
}

// Main function
int main() {
    // Add some passwords
    addPassword("johndoe", "password123", "www.example.com");
    addPassword("janedoe", "password456", "www.example2.com");

    // Find a password
    Password *password = findPassword("johndoe", "www.example.com");

    // Print the password
    printf("Username: %s\n", password->username);
    printf("Password: %s\n", password->password);
    printf("Website: %s\n", password->website);

    // Print all passwords
    printPasswords();

    return 0;
}