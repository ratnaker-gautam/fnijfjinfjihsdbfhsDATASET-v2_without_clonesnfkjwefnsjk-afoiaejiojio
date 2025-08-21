//Gemma-7B DATASET v1.0 Category: Password management ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

#define MAX_PASSWORDS 10

typedef struct Password {
    char *name;
    char *pass;
    int used;
} Password;

void generate_passwords(Password *passwords) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name = malloc(20);
        passwords[i].pass = malloc(20);
        passwords[i].used = 0;
    }
}

void set_password(Password *passwords, char *name, char *pass) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (!passwords[i].used) {
            passwords[i].name = strdup(name);
            passwords[i].pass = strdup(pass);
            passwords[i].used = 1;
            return;
        }
    }

    printf("Error: No more passwords available.\n");
    exit(1);
}

void print_passwords(Password *passwords) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].used) {
            printf("Name: %s, Password: %s\n", passwords[i].name, passwords[i].pass);
        }
    }
}

int main() {
    Password passwords[MAX_PASSWORDS];
    generate_passwords(passwords);

    set_password(passwords, "John Doe", "Secret12!");
    set_password(passwords, "Jane Doe", "Secret24!");

    print_passwords(passwords);

    return 0;
}