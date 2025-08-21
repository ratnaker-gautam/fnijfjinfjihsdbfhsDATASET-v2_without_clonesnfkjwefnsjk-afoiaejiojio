//Falcon-180B DATASET v1.0 Category: Password management ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 10
#define MAX_USERNAME_LENGTH 20
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} Password;

int main() {
    Password passwords[MAX_PASSWORDS];
    int num_passwords = 0;
    char input[MAX_USERNAME_LENGTH + MAX_PASSWORD_LENGTH + 2]; // +2 for null terminators

    while (1) {
        printf("Enter a username and password (leave blank to quit): ");
        fgets(input, sizeof(input), stdin);

        if (strlen(input) == 0) {
            break;
        }

        char *username = strtok(input, " ");
        char *password = strtok(NULL, " ");

        if (username == NULL || password == NULL) {
            printf("Invalid input format.\n");
            continue;
        }

        if (num_passwords >= MAX_PASSWORDS) {
            printf("Maximum number of passwords reached.\n");
            continue;
        }

        strcpy(passwords[num_passwords].username, username);
        strcpy(passwords[num_passwords].password, password);
        num_passwords++;

        printf("Password saved.\n");
    }

    printf("\nSaved Passwords:\n");
    for (int i = 0; i < num_passwords; i++) {
        printf("%s : %s\n", passwords[i].username, passwords[i].password);
    }

    return 0;
}