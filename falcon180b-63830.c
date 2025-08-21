//Falcon-180B DATASET v1.0 Category: Password management ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 1000
#define MAX_USERNAME_LENGTH 50
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} Password;

void addPassword(Password* passwords, int numPasswords, char* username, char* password) {
    if (numPasswords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    strcpy(passwords[numPasswords].username, username);
    strcpy(passwords[numPasswords].password, password);

    numPasswords++;
}

int findPassword(Password* passwords, int numPasswords, char* username) {
    for (int i = 0; i < numPasswords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            return i;
        }
    }

    return -1;
}

void printPasswords(Password* passwords, int numPasswords) {
    printf("Username\tPassword\n");
    for (int i = 0; i < numPasswords; i++) {
        printf("%s\t%s\n", passwords[i].username, passwords[i].password);
    }
}

int main() {
    Password passwords[MAX_PASSWORDS];
    int numPasswords = 0;

    char choice;
    do {
        printf("Password Manager\n");
        printf("1. Add password\n");
        printf("2. Find password\n");
        printf("3. Print all passwords\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
        case '1':
            char username[MAX_USERNAME_LENGTH];
            char password[MAX_PASSWORD_LENGTH];
            printf("Enter username: ");
            scanf("%s", username);
            printf("Enter password: ");
            scanf("%s", password);

            addPassword(passwords, numPasswords, username, password);
            break;

        case '2':
            char searchUsername[MAX_USERNAME_LENGTH];
            printf("Enter username to search: ");
            scanf("%s", searchUsername);

            int index = findPassword(passwords, numPasswords, searchUsername);
            if (index == -1) {
                printf("Password not found.\n");
            } else {
                printf("Password found.\n");
            }
            break;

        case '3':
            printPasswords(passwords, numPasswords);
            break;

        case '4':
            printf("Exiting...\n");
            break;

        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= '4');

    return 0;
}