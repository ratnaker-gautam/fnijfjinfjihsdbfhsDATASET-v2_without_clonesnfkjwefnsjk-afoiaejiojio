//Falcon-180B DATASET v1.0 Category: Password management ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 10
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char *username;
    char *password;
} password_t;

password_t passwords[MAX_PASSWORDS];
int num_passwords;

void add_password(char *username, char *password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    passwords[num_passwords].username = strdup(username);
    passwords[num_passwords].password = strdup(password);

    num_passwords++;
}

void display_passwords() {
    printf("Passwords:\n");

    for (int i = 0; i < num_passwords; i++) {
        printf("Username: %s\nPassword: %s\n\n", passwords[i].username, passwords[i].password);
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
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    char *usernames[] = {"john", "jane", "bob", "alice", "charlie", "david", "emily", "frank", "sarah", "mike"};
    char *passwords[] = {"password1", "password2", "password3", "password4", "password5", "password6", "password7", "password8", "password9", "password10"};

    for (int i = 0; i < 10; i++) {
        add_password(usernames[i], passwords[i]);
    }

    display_passwords();

    delete_password("bob");

    display_passwords();

    return 0;
}