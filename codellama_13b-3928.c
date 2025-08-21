//Code Llama-13B DATASET v1.0 Category: Password management ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    char username[MAX_PASSWORD_LENGTH];
    int id;
} PasswordEntry;

void addPassword(PasswordEntry *passwords, int *num_passwords, char *username, char *password) {
    // Check if the username and password are valid
    if (strlen(username) == 0 || strlen(password) == 0) {
        printf("Invalid username or password\n");
        return;
    }

    // Check if the username is already in use
    for (int i = 0; i < *num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            printf("Username already in use\n");
            return;
        }
    }

    // Add the new password entry
    PasswordEntry new_password;
    strcpy(new_password.username, username);
    strcpy(new_password.password, password);
    new_password.id = *num_passwords;
    passwords[*num_passwords] = new_password;
    (*num_passwords)++;

    printf("Password added successfully\n");
}

void changePassword(PasswordEntry *passwords, int *num_passwords, char *username, char *new_password) {
    // Check if the username and new password are valid
    if (strlen(username) == 0 || strlen(new_password) == 0) {
        printf("Invalid username or password\n");
        return;
    }

    // Check if the username is not in use
    for (int i = 0; i < *num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            strcpy(passwords[i].password, new_password);
            printf("Password changed successfully\n");
            return;
        }
    }

    printf("Username not found\n");
}

void deletePassword(PasswordEntry *passwords, int *num_passwords, char *username) {
    // Check if the username is valid
    if (strlen(username) == 0) {
        printf("Invalid username\n");
        return;
    }

    // Check if the username is not in use
    for (int i = 0; i < *num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            for (int j = i; j < *num_passwords - 1; j++) {
                passwords[j] = passwords[j + 1];
            }
            (*num_passwords)--;
            printf("Password deleted successfully\n");
            return;
        }
    }

    printf("Username not found\n");
}

int main() {
    PasswordEntry passwords[100];
    int num_passwords = 0;

    // Add passwords
    addPassword(passwords, &num_passwords, "user1", "password1");
    addPassword(passwords, &num_passwords, "user2", "password2");
    addPassword(passwords, &num_passwords, "user3", "password3");

    // Change passwords
    changePassword(passwords, &num_passwords, "user1", "new_password1");
    changePassword(passwords, &num_passwords, "user2", "new_password2");

    // Delete passwords
    deletePassword(passwords, &num_passwords, "user1");
    deletePassword(passwords, &num_passwords, "user2");

    return 0;
}