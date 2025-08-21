//Falcon-180B DATASET v1.0 Category: Password management ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100

typedef struct {
    char username[50];
    char password[100];
} password_t;

void add_password(password_t passwords[], int num_passwords, char* username, char* password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: maximum number of passwords reached.\n");
        return;
    }

    strcpy(passwords[num_passwords].username, username);
    strcpy(passwords[num_passwords].password, password);

    num_passwords++;
}

void remove_password(password_t passwords[], int num_passwords, char* username) {
    int i;

    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            memmove(&passwords[i], &passwords[i + 1], sizeof(password_t) * (num_passwords - i - 1));
            num_passwords--;
            break;
        }
    }
}

void print_passwords(password_t passwords[], int num_passwords) {
    int i;

    for (i = 0; i < num_passwords; i++) {
        printf("%s: %s\n", passwords[i].username, passwords[i].password);
    }
}

int main() {
    password_t passwords[MAX_PASSWORDS];
    int num_passwords = 0;

    add_password(passwords, num_passwords, "example1", "password1");
    add_password(passwords, num_passwords, "example2", "password2");
    add_password(passwords, num_passwords, "example3", "password3");

    print_passwords(passwords, num_passwords);

    remove_password(passwords, num_passwords, "example2");

    print_passwords(passwords, num_passwords);

    return 0;
}