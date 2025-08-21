//Falcon-180B DATASET v1.0 Category: Password management ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char *username;
    char *password;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char *username, char *password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    passwords[num_passwords].username = strdup(username);
    passwords[num_passwords].password = strdup(password);
    num_passwords++;

    printf("Password added successfully.\n");
}

void remove_password(char *username) {
    int i;
    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            free(passwords[i].username);
            free(passwords[i].password);

            passwords[i] = passwords[num_passwords - 1];
            num_passwords--;

            printf("Password removed successfully.\n");
            return;
        }
    }

    printf("Password not found.\n");
}

void list_passwords() {
    int i;
    for (i = 0; i < num_passwords; i++) {
        printf("%s: %s\n", passwords[i].username, passwords[i].password);
    }
}

void main() {
    char choice;
    while (1) {
        printf("\nPassword Management System\n");
        printf("1. Add Password\n");
        printf("2. Remove Password\n");
        printf("3. List Passwords\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
        case '1':
            char username[MAX_PASSWORD_LENGTH];
            char password[MAX_PASSWORD_LENGTH];
            printf("Enter username: ");
            scanf("%s", username);
            printf("Enter password: ");
            scanf("%s", password);
            add_password(username, password);
            break;

        case '2':
            char remove_username[MAX_PASSWORD_LENGTH];
            printf("Enter username to remove: ");
            scanf("%s", remove_username);
            remove_password(remove_username);
            break;

        case '3':
            list_passwords();
            break;

        case '4':
            printf("Exiting...\n");
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }
}