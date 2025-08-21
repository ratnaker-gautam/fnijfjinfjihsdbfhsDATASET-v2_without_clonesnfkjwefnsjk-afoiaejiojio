//GEMINI-pro DATASET v1.0 Category: Password management ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 256

typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} Password;

// Global array of passwords
Password passwords[MAX_PASSWORDS];

// Index of the last added password
int password_count = 0;

void add_password(char *username, char *password) {
    // Check if the password array is full
    if (password_count >= MAX_PASSWORDS) {
        printf("Error: Password array is full.\n");
        return;
    }

    // Copy the username and password into the array
    strcpy(passwords[password_count].username, username);
    strcpy(passwords[password_count].password, password);

    // Increment the password count
    password_count++;
}

void delete_password(char *username) {
    // Find the password in the array
    int index = -1;
    for (int i = 0; i < password_count; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            index = i;
            break;
        }
    }

    // Check if the password was found
    if (index == -1) {
        printf("Error: Password not found.\n");
        return;
    }

    // Shift the passwords down to fill the gap
    for (int i = index; i < password_count - 1; i++) {
        passwords[i] = passwords[i + 1];
    }

    // Decrement the password count
    password_count--;
}

void get_password(char *username) {
    // Find the password in the array
    int index = -1;
    for (int i = 0; i < password_count; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            index = i;
            break;
        }
    }

    // Check if the password was found
    if (index == -1) {
        printf("Error: Password not found.\n");
        return;
    }

    // Print the password
    printf("Password: %s\n", passwords[index].password);
}

void list_passwords() {
    // Print the passwords in the array
    for (int i = 0; i < password_count; i++) {
        printf("%s: %s\n", passwords[i].username, passwords[i].password);
    }
}

int main() {
    // Add some sample passwords
    add_password("admin", "password");
    add_password("user1", "secret");
    add_password("user2", "password123");

    // Get a password
    get_password("user1");

    // List all passwords
    list_passwords();

    // Delete a password
    delete_password("user2");

    // List all passwords again
    list_passwords();

    return 0;
}