//Falcon-180B DATASET v1.0 Category: Password management ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 64

typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} Password;

int main() {
    int numPasswords = 0;
    Password passwords[MAX_PASSWORDS];

    // Initialize all passwords to empty strings
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        strcpy(passwords[i].username, "");
        strcpy(passwords[i].password, "");
    }

    while (1) {
        printf("Password Manager\n");
        printf("1. Add a new password\n");
        printf("2. Search for a password\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            // Add a new password
            printf("Enter the username: ");
            scanf("%s", passwords[numPasswords].username);

            printf("Enter the password: ");
            scanf("%s", passwords[numPasswords].password);

            numPasswords++;
            break;

        case 2:
            // Search for a password
            printf("Enter the username to search for: ");
            char searchUsername[MAX_PASSWORD_LENGTH];
            scanf("%s", searchUsername);

            int found = 0;
            for (int i = 0; i < numPasswords; i++) {
                if (strcmp(searchUsername, passwords[i].username) == 0) {
                    printf("Username found! Password: %s\n", passwords[i].password);
                    found = 1;
                    break;
                }
            }

            if (!found) {
                printf("Username not found.\n");
            }
            break;

        case 3:
            // Exit
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}