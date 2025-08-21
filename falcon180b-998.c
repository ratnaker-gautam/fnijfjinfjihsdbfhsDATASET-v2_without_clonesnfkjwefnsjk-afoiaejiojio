//Falcon-180B DATASET v1.0 Category: Password management ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 32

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

    int username_length = strlen(username);
    if (username_length > MAX_PASSWORD_LENGTH) {
        printf("Error: Username too long.\n");
        return;
    }

    int password_length = strlen(password);
    if (password_length > MAX_PASSWORD_LENGTH) {
        printf("Error: Password too long.\n");
        return;
    }

    passwords[num_passwords].username = malloc(username_length + 1);
    if (passwords[num_passwords].username == NULL) {
        printf("Error: Memory allocation failed.\n");
        return;
    }

    strcpy(passwords[num_passwords].username, username);

    passwords[num_passwords].password = malloc(password_length + 1);
    if (passwords[num_passwords].password == NULL) {
        printf("Error: Memory allocation failed.\n");
        return;
    }

    strcpy(passwords[num_passwords].password, password);

    num_passwords++;
}

void remove_password(char *username) {
    int i;
    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            free(passwords[i].username);
            free(passwords[i].password);

            passwords[i] = passwords[num_passwords - 1];

            num_passwords--;

            return;
        }
    }

    printf("Error: Password not found.\n");
}

void list_passwords() {
    printf("Username\tPassword\n");
    printf("--------\t---------\n");

    int i;
    for (i = 0; i < num_passwords; i++) {
        printf("%s\t%s\n", passwords[i].username, passwords[i].password);
    }
}

int main() {
    add_password("example@gmail.com", "password123");
    add_password("example@yahoo.com", "password456");

    list_passwords();

    remove_password("example@gmail.com");

    list_passwords();

    return 0;
}