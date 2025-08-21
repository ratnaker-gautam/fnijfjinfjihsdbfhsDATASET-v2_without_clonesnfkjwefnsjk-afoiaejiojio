//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORDS 10
#define MAX_LENGTH 50

typedef struct {
    char *username;
    char *password;
} password_t;

password_t passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char *username, char *password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached\n");
        return;
    }

    passwords[num_passwords].username = username;
    passwords[num_passwords].password = password;
    num_passwords++;
}

void list_passwords() {
    int i;
    for (i = 0; i < num_passwords; i++) {
        printf("%d: %s (%s)\n", i, passwords[i].username, passwords[i].password);
    }
}

int check_password(char *username, char *password) {
    int i;
    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0 && strcmp(passwords[i].password, password) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    char *username;
    char *password;

    // Add passwords
    add_password("user1", "password1");
    add_password("user2", "password2");
    add_password("user3", "password3");

    // List passwords
    list_passwords();

    // Check password
    int index = check_password("user2", "password2");
    if (index != -1) {
        printf("Password found: %d\n", index);
    } else {
        printf("Password not found\n");
    }

    return 0;
}