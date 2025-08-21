//Gemma-7B DATASET v1.0 Category: Password management ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 10

typedef struct Password {
    char name[20];
    char password[20];
    int used;
} Password;

void create_passwords(Password *passwords) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name[0] = '\0';
        passwords[i].password[0] = '\0';
        passwords[i].used = 0;
    }
}

void add_password(Password *passwords, char *name, char *password) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].name[0] == '\0') {
            strcpy(passwords[i].name, name);
            strcpy(passwords[i].password, password);
            passwords[i].used = 1;
            return;
        }
    }

    printf("Error: No more passwords can be added.\n");
}

void list_passwords(Password *passwords) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].used) {
            printf("%s: %s\n", passwords[i].name, passwords[i].password);
        }
    }
}

int main() {
    Password passwords[MAX_PASSWORDS];
    create_passwords(passwords);

    add_password(passwords, "Bob", "Secret");
    add_password(passwords, "Alice", "Strong");
    add_password(passwords, "Tom", "Weak");

    list_passwords(passwords);

    return 0;
}