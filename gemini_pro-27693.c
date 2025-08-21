//GEMINI-pro DATASET v1.0 Category: Password management ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char *password;
    char *website;
    char *username;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char *password, char *website, char *username) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Too many passwords!\n");
        return;
    }

    passwords[num_passwords].password = strdup(password);
    passwords[num_passwords].website = strdup(website);
    passwords[num_passwords].username = strdup(username);

    num_passwords++;
}

void print_passwords() {
    for (int i = 0; i < num_passwords; i++) {
        printf("Password: %s\n", passwords[i].password);
        printf("Website: %s\n", passwords[i].website);
        printf("Username: %s\n\n", passwords[i].username);
    }
}

void free_passwords() {
    for (int i = 0; i < num_passwords; i++) {
        free(passwords[i].password);
        free(passwords[i].website);
        free(passwords[i].username);
    }
}

int main() {
    add_password("password1", "website1.com", "username1");
    add_password("password2", "website2.com", "username2");
    add_password("password3", "website3.com", "username3");

    print_passwords();
    free_passwords();

    return 0;
}