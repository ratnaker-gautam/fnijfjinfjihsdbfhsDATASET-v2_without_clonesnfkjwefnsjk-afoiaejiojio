//Falcon-180B DATASET v1.0 Category: Password management ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} Password;

void addPassword(Password *passwords, int numPasswords, char *username, char *password) {
    if (numPasswords >= MAX_PASSWORDS) {
        printf("Error: maximum number of passwords reached.\n");
        return;
    }

    strcpy(passwords[numPasswords].username, username);
    strcpy(passwords[numPasswords].password, password);
    numPasswords++;
}

int findPassword(Password *passwords, int numPasswords, char *username) {
    for (int i = 0; i < numPasswords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            printf("Password for %s: %s\n", username, passwords[i].password);
            return 1;
        }
    }
    printf("Password not found.\n");
    return 0;
}

int main() {
    Password passwords[MAX_PASSWORDS];
    int numPasswords = 0;

    char choice;
    while (1) {
        printf("\nPassword Manager\n");
        printf("1. Add password\n");
        printf("2. Find password\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
        case '1':
            char username[MAX_PASSWORD_LENGTH], password[MAX_PASSWORD_LENGTH];
            printf("Enter username: ");
            scanf("%s", username);
            printf("Enter password: ");
            scanf("%s", password);
            addPassword(passwords, numPasswords, username, password);
            break;

        case '2':
            char searchUsername[MAX_PASSWORD_LENGTH];
            printf("Enter username to search: ");
            scanf("%s", searchUsername);
            findPassword(passwords, numPasswords, searchUsername);
            break;

        case '3':
            exit(0);

        default:
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}