//Falcon-180B DATASET v1.0 Category: Password management ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100

typedef struct {
    char *username;
    char *password;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char *username, char *password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: cannot add more passwords.\n");
        return;
    }

    Password *new_password = &passwords[num_passwords];
    new_password->username = strdup(username);
    new_password->password = strdup(password);

    num_passwords++;
}

void print_passwords() {
    printf("Passwords:\n");
    for (int i = 0; i < num_passwords; i++) {
        printf("%s -> %s\n", passwords[i].username, passwords[i].password);
    }
}

void delete_password(char *username) {
    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            free(passwords[i].username);
            free(passwords[i].password);

            for (int j = i; j < num_passwords - 1; j++) {
                passwords[j] = passwords[j + 1];
            }

            num_passwords--;

            printf("Password deleted.\n");
            return;
        }
    }

    printf("Password not found.\n");
}

void change_password(char *username, char *new_password) {
    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            free(passwords[i].password);
            passwords[i].password = strdup(new_password);

            printf("Password changed.\n");
            return;
        }
    }

    printf("Password not found.\n");
}

int main() {
    add_password("example@example.com", "password123");
    add_password("test@test.com", "testpassword");

    print_passwords();

    delete_password("example@example.com");

    print_passwords();

    change_password("test@test.com", "newtestpassword");

    print_passwords();

    return 0;
}