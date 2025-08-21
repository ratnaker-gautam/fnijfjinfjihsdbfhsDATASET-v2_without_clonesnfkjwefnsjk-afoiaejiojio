//Gemma-7B DATASET v1.0 Category: Password management ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORDS 10

typedef struct Password {
    char *name;
    char *password;
    int used;
} Password;

Password passwords[MAX_PASSWORDS];

void generate_passwords() {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name = malloc(20);
        passwords[i].password = malloc(20);
        passwords[i].used = 0;
    }
}

void store_password(char *name, char *password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].used == 0) {
            passwords[i].name = strdup(name);
            passwords[i].password = strdup(password);
            passwords[i].used = 1;
            return;
        }
    }

    printf("Error: Password storage failed.\n");
}

char *retrieve_password(char *name) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].name && strcmp(passwords[i].name, name) == 0) {
            return passwords[i].password;
        }
    }

    return NULL;
}

int main() {
    generate_passwords();

    store_password("John Doe", "Secret123!");
    store_password("Jane Doe", "StrongPass!");

    char *password = retrieve_password("John Doe");
    if (password) {
        printf("Retrieved password: %s\n", password);
    } else {
        printf("Error: Password retrieval failed.\n");
    }

    return 0;
}