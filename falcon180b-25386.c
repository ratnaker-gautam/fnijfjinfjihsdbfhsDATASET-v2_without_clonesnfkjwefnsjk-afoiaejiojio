//Falcon-180B DATASET v1.0 Category: Password management ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100
#define MAX_USERNAME_LENGTH 20
#define MAX_PASSWORD_LENGTH 32

struct Password {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
};

int main() {
    int numPasswords = 0;
    struct Password passwords[MAX_PASSWORDS];

    printf("Welcome to the Happy Password Manager!\n");

    while (numPasswords < MAX_PASSWORDS) {
        printf("Enter a username and password (or type 'done' to finish):\n");
        char input[100];
        fgets(input, 100, stdin);

        if (strcmp(input, "done") == 0) {
            break;
        }

        char *username = strtok(input, " ");
        char *password = strtok(NULL, " ");

        if (username == NULL || password == NULL) {
            printf("Invalid input. Please try again.\n");
            continue;
        }

        if (strlen(username) > MAX_USERNAME_LENGTH || strlen(password) > MAX_PASSWORD_LENGTH) {
            printf("Username or password is too long. Please try again.\n");
            continue;
        }

        strcpy(passwords[numPasswords].username, username);
        strcpy(passwords[numPasswords].password, password);
        numPasswords++;
    }

    printf("Your passwords have been saved! Here they are:\n");

    for (int i = 0; i < numPasswords; i++) {
        printf("Username: %s\nPassword: %s\n", passwords[i].username, passwords[i].password);
    }

    return 0;
}