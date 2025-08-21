//Gemma-7B DATASET v1.0 Category: Password management ; Style: cheerful
#include <stdio.h>
#include <string.h>

#define MAX_PASSWORDS 10

typedef struct Password {
    char name[20];
    char password[20];
    int used;
} Password;

void generate_passwords(Password *passwords, int num_passwords) {
    for (int i = 0; i < num_passwords; i++) {
        passwords[i].used = 0;
        passwords[i].name[0] = '\0';
        passwords[i].password[0] = '\0';
    }
}

void set_password(Password *passwords, int index, char *name, char *password) {
    passwords[index].used = 1;
    strcpy(passwords[index].name, name);
    strcpy(passwords[index].password, password);
}

char *get_password(Password *passwords, char *name) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].used && strcmp(passwords[i].name, name) == 0) {
            return passwords[i].password;
        }
    }

    return NULL;
}

int main() {
    Password passwords[MAX_PASSWORDS];
    generate_passwords(passwords, MAX_PASSWORDS);

    set_password(passwords, 0, "John Doe", "Secret12!");
    set_password(passwords, 1, "Jane Doe", "StrongPaswd!");

    char *password = get_password(passwords, "John Doe");

    if (password) {
        printf("Password for John Doe: %s\n", password);
    } else {
        printf("No password found for John Doe.\n");
    }

    return 0;
}