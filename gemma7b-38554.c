//Gemma-7B DATASET v1.0 Category: Password management ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORDS 10
#define PASSWORD_LENGTH 20

typedef struct Password {
    char *name;
    char *password;
    int used;
} Password;

Password passwords[MAX_PASSWORDS];

void init_passwords() {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name = NULL;
        passwords[i].password = NULL;
        passwords[i].used = 0;
    }
}

void add_password(char *name, char *password) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].name == NULL) {
            passwords[i].name = strdup(name);
            passwords[i].password = strdup(password);
            passwords[i].used = 1;
            return;
        }
    }

    printf("Error: Too many passwords.\n");
}

void print_passwords() {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].used) {
            printf("Name: %s, Password: %s\n", passwords[i].name, passwords[i].password);
        }
    }
}

int main() {
    init_passwords();

    add_password("John Doe", "Secret12!");
    add_password("Jane Doe", "Secret24!");
    add_password("Mr. Smith", "Secret36!");

    print_passwords();

    return 0;
}