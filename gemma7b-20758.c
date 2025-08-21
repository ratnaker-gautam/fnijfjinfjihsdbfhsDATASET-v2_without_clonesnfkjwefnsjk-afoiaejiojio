//Gemma-7B DATASET v1.0 Category: Password management ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 10

typedef struct Password {
    char *name;
    char *password;
    int used;
} Password;

Password passwords[MAX_PASSWORDS];

void insertPassword(char *name, char *password) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].used == 0) {
            passwords[i].name = strdup(name);
            passwords[i].password = strdup(password);
            passwords[i].used = 1;
            return;
        }
    }

    printf("Error: Password list full.\n");
}

char *findPassword(char *name) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].name && strcmp(passwords[i].name, name) == 0) {
            return passwords[i].password;
        }
    }

    return NULL;
}

int main() {
    insertPassword("John Doe", "secret");
    insertPassword("Jane Doe", "another secret");

    char *password = findPassword("John Doe");

    if (password) {
        printf("Password for John Doe: %s\n", password);
    } else {
        printf("Error: Password not found.\n");
    }

    return 0;
}