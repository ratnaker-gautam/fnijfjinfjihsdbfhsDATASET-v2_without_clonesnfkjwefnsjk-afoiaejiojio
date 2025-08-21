//Falcon-180B DATASET v1.0 Category: Password management ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_USERNAME_LENGTH 50
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} Password;

int main() {
    Password passwords[MAX_PASSWORDS];
    int numPasswords = 0;

    // Initialize all passwords to empty strings
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        strcpy(passwords[i].username, "");
        strcpy(passwords[i].password, "");
    }

    // Main menu loop
    while (1) {
        printf("\nPassword Manager\n");
        printf("1. Add password\n");
        printf("2. Edit password\n");
        printf("3. Delete password\n");
        printf("4. View passwords\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &numPasswords);

        switch (numPasswords) {
        case 1:
            // Add password
            if (numPasswords >= MAX_PASSWORDS) {
                printf("Error: Maximum number of passwords reached.\n");
            } else {
                printf("Enter username: ");
                scanf("%s", passwords[numPasswords].username);
                printf("Enter password: ");
                scanf("%s", passwords[numPasswords].password);
                printf("Password added successfully.\n");
                numPasswords++;
            }
            break;

        case 2:
            // Edit password
            if (numPasswords >= MAX_PASSWORDS) {
                printf("Error: No password found.\n");
            } else {
                printf("Enter new username: ");
                scanf("%s", passwords[numPasswords].username);
                printf("Enter new password: ");
                scanf("%s", passwords[numPasswords].password);
                printf("Password updated successfully.\n");
            }
            break;

        case 3:
            // Delete password
            if (numPasswords >= MAX_PASSWORDS) {
                printf("Error: No password found.\n");
            } else {
                printf("Are you sure you want to delete this password? (y/n): ");
                char choice;
                scanf("%c", &choice);
                if (choice == 'y' || choice == 'Y') {
                    strcpy(passwords[numPasswords].username, "");
                    strcpy(passwords[numPasswords].password, "");
                    printf("Password deleted successfully.\n");
                }
            }
            break;

        case 4:
            // View passwords
            for (int i = 0; i < numPasswords; i++) {
                printf("%s - %s\n", passwords[i].username, passwords[i].password);
            }
            break;

        case 5:
            exit(0);

        default:
            printf("Error: Invalid choice.\n");
        }
    }

    return 0;
}