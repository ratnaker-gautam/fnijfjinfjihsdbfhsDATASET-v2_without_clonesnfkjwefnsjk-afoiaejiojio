//Falcon-180B DATASET v1.0 Category: Password management ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LEN 100

typedef struct {
    char username[MAX_PASSWORD_LEN];
    char password[MAX_PASSWORD_LEN];
} Password;

Password passwords[MAX_PASSWORDS];
int numPasswords = 0;

void addPassword(char* username, char* password) {
    if (numPasswords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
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
            strcpy(passwords[i].username, "");
            strcpy(passwords[i].password, "");

            printf("Password removed for %s.\n", username);
            return;
        }
    }

    printf("Error: Password not found for %s.\n", username);
}

void viewPasswords() {
    int i;
    for (i = 0; i < numPasswords; i++) {
        if (passwords[i].username[0]!= '\0') {
            printf("Username: %s\nPassword: %s\n", passwords[i].username, passwords[i].password);
        }
    }
}

int main() {
    char choice;
    while (1) {
        printf("\n");
        printf("1. Add password\n");
        printf("2. Remove password\n");
        printf("3. View passwords\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
        case '1':
            char username[MAX_PASSWORD_LEN];
            char password[MAX_PASSWORD_LEN];

            printf("Enter username: ");
            scanf("%s", username);

            printf("Enter password: ");
            scanf("%s", password);

            addPassword(username, password);
            break;

        case '2':
            char removeUsername[MAX_PASSWORD_LEN];

            printf("Enter username to remove: ");
            scanf("%s", removeUsername);

            removePassword(removeUsername);
            break;

        case '3':
            viewPasswords();
            break;

        case '4':
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}