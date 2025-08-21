//Gemma-7B DATASET v1.0 Category: Password management ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

#define MAX_PASSWORDS 10

typedef struct Password {
    char *name;
    char *password;
    int used;
} Password;

void generate_passwords(Password *passwords) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name = malloc(20);
        passwords[i].password = malloc(20);
        passwords[i].used = 0;
    }
}

void add_password(Password *passwords, char *name, char *password) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (!passwords[i].used) {
            passwords[i].name = strdup(name);
            passwords[i].password = strdup(password);
            passwords[i].used = 1;
            return;
        }
    }

    fprintf(stderr, "Error: No more passwords can be added.\n");
    exit(1);
}

int main() {
    Password passwords[MAX_PASSWORDS];
    generate_passwords(passwords);

    add_password(passwords, "John Doe", "Secret123");
    add_password(passwords, "Jane Doe", "Secret456");
    add_password(passwords, "Bob Smith", "Secret789");

    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].used) {
            printf("Name: %s, Password: %s\n", passwords[i].name, passwords[i].password);
        }
    }

    return 0;
}