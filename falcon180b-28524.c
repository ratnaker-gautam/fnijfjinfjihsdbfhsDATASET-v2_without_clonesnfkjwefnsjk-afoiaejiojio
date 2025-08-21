//Falcon-180B DATASET v1.0 Category: Password management ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 10
#define MAX_USERNAME_LENGTH 20
#define MAX_PASSWORD_LENGTH 30

struct Password {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
};

int main() {
    int numPasswords = 0;
    struct Password passwords[MAX_PASSWORDS];

    //initialize passwords with default values
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        strcpy(passwords[i].username, "default");
        strcpy(passwords[i].password, "default");
    }

    while (1) {
        printf("\nPassword Manager\n");
        printf("1. Add a new password\n");
        printf("2. View existing passwords\n");
        printf("3. Exit\n");

        int choice = 0;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            //add a new password
            char newUsername[MAX_USERNAME_LENGTH];
            char newPassword[MAX_PASSWORD_LENGTH];

            printf("\nEnter the new username: ");
            scanf("%s", newUsername);

            printf("\nEnter the new password: ");
            scanf("%s", newPassword);

            for (int i = 0; i < MAX_PASSWORDS; i++) {
                if (strcmp(passwords[i].username, "default") == 0) {
                    strcpy(passwords[i].username, newUsername);
                    strcpy(passwords[i].password, newPassword);
                    numPasswords++;
                    printf("\nPassword added successfully!\n");
                    break;
                }
            }

            if (numPasswords == MAX_PASSWORDS) {
                printf("\nMaximum number of passwords reached!\n");
            }

            break;

        case 2:
            //view existing passwords
            printf("\nExisting passwords:\n");

            for (int i = 0; i < MAX_PASSWORDS; i++) {
                if (strcmp(passwords[i].username, "default")!= 0) {
                    printf("\n%s - %s\n", passwords[i].username, passwords[i].password);
                }
            }

            break;

        case 3:
            //exit program
            exit(0);

        default:
            printf("\nInvalid choice!\n");
        }
    }

    return 0;
}