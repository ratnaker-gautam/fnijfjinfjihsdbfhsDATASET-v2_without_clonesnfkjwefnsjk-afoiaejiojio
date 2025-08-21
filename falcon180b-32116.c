//Falcon-180B DATASET v1.0 Category: Password management ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define PASSWORD_LENGTH 20

typedef struct {
    char username[50];
    char password[PASSWORD_LENGTH];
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
            memset(passwords[i].password, '\0', strlen(passwords[i].password));
            printf("Password for %s has been removed.\n", username);
            return;
        }
    }

    printf("Error: password not found for user %s.\n", username);
}

void viewPasswords() {
    if (numPasswords == 0) {
        printf("No passwords found.\n");
        return;
    }

    printf("Username\tPassword\n");
    for (int i = 0; i < numPasswords; i++) {
        printf("%s\t%s\n", passwords[i].username, passwords[i].password);
    }
}

int main() {
    char choice;

    while (1) {
        printf("\nPassword Manager\n");
        printf("A. Add password\n");
        printf("B. Remove password\n");
        printf("C. View passwords\n");
        printf("Q. Quit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
        case 'A':
            char username[50], password[PASSWORD_LENGTH];
            printf("Enter username: ");
            scanf("%s", username);
            printf("Enter password: ");
            scanf("%s", password);
            addPassword(username, password);
            break;

        case 'B':
            char removeUsername[50];
            printf("Enter username: ");
            scanf("%s", removeUsername);
            removePassword(removeUsername);
            break;

        case 'C':
            viewPasswords();
            break;

        case 'Q':
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}