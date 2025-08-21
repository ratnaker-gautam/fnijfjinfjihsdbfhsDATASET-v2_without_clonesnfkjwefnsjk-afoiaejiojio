//Gemma-7B DATASET v1.0 Category: Password management ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORDS 10

typedef struct Password {
    char *name;
    char *password;
} Password;

void initializePasswords(Password *passwords) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name = malloc(20);
        passwords[i].password = malloc(20);
    }
}

void addPassword(Password *passwords, char *name, char *password) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].name == NULL) {
            passwords[i].name = strdup(name);
            passwords[i].password = strdup(password);
            return;
        }
    }

    printf("Error: No more passwords can be added.\n");
}

void printPasswords(Password *passwords) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].name) {
            printf("Name: %s, Password: %s\n", passwords[i].name, passwords[i].password);
        }
    }
}

int main() {
    Password passwords[MAX_PASSWORDS];
    initializePasswords(passwords);

    addPassword(passwords, "Romeo", "Montague");
    addPassword(passwords, "Juliet", "Capulet");
    addPassword(passwords, "Benvolio", "Mercutio");

    printPasswords(passwords);

    return 0;
}