//Gemma-7B DATASET v1.0 Category: Password management ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 256

typedef struct Password {
    char *name;
    char *password;
    struct Password *next;
} Password;

void addPassword(Password **head) {
    Password *newPass = malloc(sizeof(Password));
    newPass->name = malloc(MAX_PASSWORD_LENGTH);
    newPass->password = malloc(MAX_PASSWORD_LENGTH);
    newPass->next = NULL;

    printf("Enter name:");
    scanf("%s", newPass->name);

    printf("Enter password:");
    scanf("%s", newPass->password);

    if (*head == NULL) {
        *head = newPass;
    } else {
        (*head)->next = newPass;
    }
}

void displayPasswords(Password *head) {
    while (head) {
        printf("Name: %s\n", head->name);
        printf("Password: %s\n", head->password);
        printf("\n");
        head = head->next;
    }
}

int main() {
    Password *passwords = NULL;

    while (1) {
        printf("Enter 1 to add a password, 2 to display passwords, or 3 to exit:");
        int choice = scanf("%d");

        switch (choice) {
            case 1:
                addPassword(&passwords);
                break;
            case 2:
                displayPasswords(passwords);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}