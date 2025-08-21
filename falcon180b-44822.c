//Falcon-180B DATASET v1.0 Category: Password management ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char username[50];
    char password[50];
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char* username, char* password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Maximum number of passwords reached.\n");
        return;
    }

    strncpy(passwords[num_passwords].username, username, 50);
    strncpy(passwords[num_passwords].password, password, 50);

    num_passwords++;
}

void remove_password(char* username) {
    int i;
    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            memset(&passwords[i], 0, sizeof(Password));
            printf("Password removed for %s.\n", username);
            return;
        }
    }

    printf("Password not found for %s.\n", username);
}

void display_passwords() {
    int i;
    for (i = 0; i < num_passwords; i++) {
        printf("%s: %s\n", passwords[i].username, passwords[i].password);
    }
}

int main() {
    add_password("john", "password123");
    add_password("jane", "qwerty456");
    display_passwords();
    remove_password("john");
    display_passwords();
    return 0;
}