//Falcon-180B DATASET v1.0 Category: Password management ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 1000
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char site[MAX_PASSWORD_LENGTH];
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} password_t;

password_t passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char *site, char *username, char *password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Too many passwords.\n");
        return;
    }

    strncpy(passwords[num_passwords].site, site, MAX_PASSWORD_LENGTH);
    strncpy(passwords[num_passwords].username, username, MAX_PASSWORD_LENGTH);
    strncpy(passwords[num_passwords].password, password, MAX_PASSWORD_LENGTH);

    num_passwords++;
}

void print_passwords() {
    if (num_passwords == 0) {
        printf("No passwords found.\n");
        return;
    }

    printf("Site\tUsername\tPassword\n");
    for (int i = 0; i < num_passwords; i++) {
        printf("%s\t%s\t%s\n", passwords[i].site, passwords[i].username, passwords[i].password);
    }
}

void main() {
    add_password("example.com", "user123", "password123");
    add_password("google.com", "user456", "password456");

    print_passwords();

    return 0;
}