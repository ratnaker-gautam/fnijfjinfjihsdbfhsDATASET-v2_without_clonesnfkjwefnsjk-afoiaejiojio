//Gemma-7B DATASET v1.0 Category: Password management ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 10
#define MAX_PASSWORD_LENGTH 20

typedef struct Password {
    char *name;
    char *password;
    struct Password *next;
} Password;

int main() {
    Password *passwords = NULL;
    char command;
    int i;

    printf("Welcome to the Crazy Password Manager!\n");
    printf("Please select an option:\n");
    printf("1. Add a new password\n");
    printf("2. View all passwords\n");
    printf("3. Delete a password\n");
    printf("4. Exit\n");

    scanf(" %c", &command);

    switch (command) {
        case '1':
            addPassword(&passwords);
            break;
        case '2':
            viewPasswords(passwords);
            break;
        case '3':
            deletePassword(&passwords);
            break;
        case '4':
            exit(0);
            break;
        default:
            printf("Invalid command.\n");
    }

    return 0;
}

void addPassword(Password **passwords) {
    Password *newPassword = malloc(sizeof(Password));
    newPassword->name = malloc(MAX_PASSWORD_LENGTH);
    newPassword->password = malloc(MAX_PASSWORD_LENGTH);
    newPassword->next = NULL;

    printf("Enter the name of the password:** ");
    scanf(" %s", newPassword->name);

    printf("Enter the password:** ");
    scanf(" %s", newPassword->password);

    if (*passwords == NULL) {
        *passwords = newPassword;
    } else {
        (*passwords)->next = newPassword;
        *passwords = newPassword;
    }
}

void viewPasswords(Password *passwords) {
    Password *currentPassword = passwords;

    printf("List of passwords:\n");
    while (currentPassword) {
        printf("Name: %s, Password: %s\n", currentPassword->name, currentPassword->password);
        currentPassword = currentPassword->next;
    }
}

void deletePassword(Password **passwords) {
    char name[MAX_PASSWORD_LENGTH];

    printf("Enter the name of the password to delete:");
    scanf(" %s", name);

    Password *previousPassword = NULL;
    Password *currentPassword = passwords;

    while (currentPassword) {
        if (strcmp(currentPassword->name, name) == 0) {
            if (previousPassword) {
                previousPassword->next = currentPassword->next;
            } else {
                *passwords = currentPassword->next;
            }
            free(currentPassword->name);
            free(currentPassword->password);
            free(currentPassword);
            return;
        }
        previousPassword = currentPassword;
        currentPassword = currentPassword->next;
    }

    printf("Password not found.\n");
}