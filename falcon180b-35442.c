//Falcon-180B DATASET v1.0 Category: Password management ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char username[50];
    char password[50];
} Password;

int main() {
    Password passwords[MAX_PASSWORDS];
    int numPasswords = 0;
    char choice;

    // Initialize passwords array with empty strings
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        strcpy(passwords[i].username, "");
        strcpy(passwords[i].password, "");
    }

    // Main loop
    while (1) {
        printf("\nPassword Manager\n");
        printf("================\n");
        printf("1. Add password\n");
        printf("2. Delete password\n");
        printf("3. View passwords\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
        case '1': // Add password
            if (numPasswords >= MAX_PASSWORDS) {
                printf("Maximum number of passwords reached.\n");
            } else {
                printf("Enter username: ");
                scanf("%s", passwords[numPasswords].username);
                printf("Enter password: ");
                scanf("%s", passwords[numPasswords].password);
                numPasswords++;
            }
            break;

        case '2': // Delete password
            if (numPasswords == 0) {
                printf("No passwords to delete.\n");
            } else {
                printf("Enter username of password to delete: ");
                scanf("%s", passwords[0].username);
                for (int i = 1; i < numPasswords; i++) {
                    strcpy(passwords[i-1].username, passwords[i].username);
                    strcpy(passwords[i-1].password, passwords[i].password);
                }
                numPasswords--;
            }
            break;

        case '3': // View passwords
            if (numPasswords == 0) {
                printf("No passwords to view.\n");
            } else {
                printf("Passwords:\n");
                for (int i = 0; i < numPasswords; i++) {
                    printf("%s - %s\n", passwords[i].username, passwords[i].password);
                }
            }
            break;

        case '4': // Exit
            exit(0);

        default:
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}