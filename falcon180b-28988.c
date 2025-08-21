//Falcon-180B DATASET v1.0 Category: Password management ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} password_t;

int main() {
    int num_passwords = 0;
    password_t passwords[MAX_PASSWORDS];

    // Initialize all passwords to empty strings
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        strcpy(passwords[i].username, "");
        strcpy(passwords[i].password, "");
    }

    // Menu loop
    while (1) {
        printf("\nPassword Manager Menu:\n");
        printf("1. Add a new password\n");
        printf("2. Edit an existing password\n");
        printf("3. Delete a password\n");
        printf("4. View all passwords\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &num_passwords);

        switch (num_passwords) {
            case 1: { // Add a new password
                printf("Enter username: ");
                scanf("%s", passwords[num_passwords].username);
                printf("Enter password: ");
                scanf("%s", passwords[num_passwords].password);
                break;
            }
            case 2: { // Edit an existing password
                printf("Enter username to edit: ");
                scanf("%s", passwords[num_passwords].username);
                printf("Enter new password: ");
                scanf("%s", passwords[num_passwords].password);
                break;
            }
            case 3: { // Delete a password
                printf("Enter username to delete: ");
                scanf("%s", passwords[num_passwords].username);
                break;
            }
            case 4: { // View all passwords
                printf("Username\tPassword\n");
                for (int i = 0; i < num_passwords; i++) {
                    printf("%s\t%s\n", passwords[i].username, passwords[i].password);
                }
                break;
            }
            case 5: { // Exit
                printf("Exiting...\n");
                return 0;
            }
            default: { // Invalid choice
                printf("Invalid choice!\n");
            }
        }
    }

    return 0;
}