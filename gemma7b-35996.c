//Gemma-7B DATASET v1.0 Category: Password management ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORDS 10

typedef struct Password {
    char *name;
    char *password;
    int valid;
} Password;

void initialize_passwords(Password *passwords) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name = NULL;
        passwords[i].password = NULL;
        passwords[i].valid = 0;
    }
}

void add_password(Password *passwords, char *name, char *password) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].name == NULL) {
            passwords[i].name = strdup(name);
            passwords[i].password = strdup(password);
            passwords[i].valid = 1;
            return;
        }
    }

    printf("Error: Maximum number of passwords exceeded.\n");
}

void list_passwords(Password *passwords) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].valid) {
            printf("%s: %s\n", passwords[i].name, passwords[i].password);
        }
    }
}

int main() {
    Password passwords[MAX_PASSWORDS];
    initialize_passwords(passwords);

    add_password(passwords, "John Doe", "Secret123!");
    add_password(passwords, "Jane Doe", "Secret456!");
    add_password(passwords, "Peter Pan", "Neverland1!");

    list_passwords(passwords);

    return 0;
}