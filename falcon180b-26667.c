//Falcon-180B DATASET v1.0 Category: Password management ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 64

typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char *username, char *password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    strcpy(passwords[num_passwords].username, username);
    strcpy(passwords[num_passwords].password, password);

    num_passwords++;
}

int find_password(char *username) {
    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            return i;
        }
    }

    return -1;
}

char *get_password(char *username) {
    int index = find_password(username);

    if (index == -1) {
        return NULL;
    }

    return passwords[index].password;
}

void print_passwords() {
    printf("Passwords:\n");

    for (int i = 0; i < num_passwords; i++) {
        printf("%s: %s\n", passwords[i].username, passwords[i].password);
    }
}

int main() {
    add_password("example@example.com", "password123");
    add_password("test@test.com", "testpassword");

    char *password1 = get_password("example@example.com");
    char *password2 = get_password("test@test.com");

    printf("Password for example@example.com: %s\n", password1);
    printf("Password for test@test.com: %s\n", password2);

    print_passwords();

    return 0;
}