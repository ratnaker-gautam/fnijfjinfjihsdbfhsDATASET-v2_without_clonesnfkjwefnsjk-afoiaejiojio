//Gemma-7B DATASET v1.0 Category: Password management ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORDS 10

typedef struct Password {
    char *name;
    char *password;
    int used;
} Password;

Password passwords[MAX_PASSWORDS];

void init_passwords() {
    int i = 0;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name = NULL;
        passwords[i].password = NULL;
        passwords[i].used = 0;
    }
}

void add_password(char *name, char *password) {
    int i = 0;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].name == NULL) {
            passwords[i].name = strdup(name);
            passwords[i].password = strdup(password);
            passwords[i].used = 1;
            return;
        }
    }

    printf("Error: No more passwords can be added.\n");
}

void list_passwords() {
    int i = 0;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].used) {
            printf("Name: %s, Password: %s\n", passwords[i].name, passwords[i].password);
        }
    }
}

int main() {
    init_passwords();

    add_password("John Doe", "Secret123!");
    add_password("Jane Doe", "Secret456!");
    add_password("Bob Smith", "Secret789!");

    list_passwords();

    return 0;
}