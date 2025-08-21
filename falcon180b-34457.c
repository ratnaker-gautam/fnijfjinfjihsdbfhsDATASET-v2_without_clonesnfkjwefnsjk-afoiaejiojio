//Falcon-180B DATASET v1.0 Category: Password management ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 1000
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} Password;

Password passwords[MAX_PASSWORDS];
int numPasswords = 0;

void addPassword(char* username, char* password) {
    if (numPasswords >= MAX_PASSWORDS) {
        printf("Error: maximum number of passwords reached.\n");
        return;
    }

    strcpy(passwords[numPasswords].username, username);
    strcpy(passwords[numPasswords].password, password);
    numPasswords++;
}

void removePassword(char* username) {
    int i;

    for (i = 0; i < numPasswords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            memset(passwords[i].username, 0, MAX_PASSWORD_LENGTH);
            memset(passwords[i].password, 0, MAX_PASSWORD_LENGTH);
            numPasswords--;
            return;
        }
    }

    printf("Error: password not found.\n");
}

void displayPasswords() {
    int i;

    for (i = 0; i < numPasswords; i++) {
        printf("%s : %s\n", passwords[i].username, passwords[i].password);
    }
}

int main() {
    char choice;

    while (1) {
        printf("\nPassword Manager\n");
        printf("1. Add password\n");
        printf("2. Remove password\n");
        printf("3. Display passwords\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                char username[MAX_PASSWORD_LENGTH], password[MAX_PASSWORD_LENGTH];
                printf("Enter username: ");
                scanf("%s", username);
                printf("Enter password: ");
                scanf("%s", password);
                addPassword(username, password);
                break;

            case '2':
                char removeUsername[MAX_PASSWORD_LENGTH];
                printf("Enter username to remove: ");
                scanf("%s", removeUsername);
                removePassword(removeUsername);
                break;

            case '3':
                displayPasswords();
                break;

            case '4':
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}