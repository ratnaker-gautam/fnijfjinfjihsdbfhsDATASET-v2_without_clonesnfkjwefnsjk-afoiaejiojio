//Falcon-180B DATASET v1.0 Category: Password management ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} password_t;

password_t passwords[MAX_PASSWORDS];

int num_passwords = 0;

void add_password(char *username, char *password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    strcpy(passwords[num_passwords].username, username);
    strcpy(passwords[num_passwords].password, password);

    num_passwords++;
}

int find_password(char *username) {
    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            return i;
        }
    }

    return -1;
}

void delete_password(char *username) {
    int index = find_password(username);

    if (index == -1) {
        printf("Error: Password not found.\n");
        return;
    }

    memset(passwords[index].username, 0, MAX_PASSWORD_LENGTH);
    memset(passwords[index].password, 0, MAX_PASSWORD_LENGTH);

    num_passwords--;
}

void print_passwords() {
    printf("Passwords:\n");

    for (int i = 0; i < num_passwords; i++) {
        printf("%s - %s\n", passwords[i].username, passwords[i].password);
    }
}

int main() {
    add_password("example@gmail.com", "password123");
    add_password("example2@gmail.com", "password456");

    print_passwords();

    delete_password("example@gmail.com");

    print_passwords();

    return 0;
}