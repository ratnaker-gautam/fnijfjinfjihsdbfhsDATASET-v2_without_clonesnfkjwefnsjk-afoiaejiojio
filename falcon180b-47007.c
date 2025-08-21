//Falcon-180B DATASET v1.0 Category: Password management ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 10
#define MAX_PASSWORD_LENGTH 20

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int length;
} password_t;

password_t passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char* password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    int length = strlen(password);
    if (length > MAX_PASSWORD_LENGTH) {
        printf("Error: Password is too long.\n");
        return;
    }

    strcpy(passwords[num_passwords].password, password);
    passwords[num_passwords].length = length;
    num_passwords++;
}

void remove_password(int index) {
    if (index < 0 || index >= num_passwords) {
        printf("Error: Invalid password index.\n");
        return;
    }

    num_passwords--;
    for (int i = index; i < num_passwords; i++) {
        strcpy(passwords[i].password, passwords[i + 1].password);
        passwords[i].length = passwords[i + 1].length;
    }
}

void print_passwords() {
    if (num_passwords == 0) {
        printf("No passwords found.\n");
        return;
    }

    for (int i = 0; i < num_passwords; i++) {
        printf("Password %d: %s\n", i + 1, passwords[i].password);
    }
}

int main() {
    add_password("password1");
    add_password("password2");
    add_password("password3");

    print_passwords();

    remove_password(1);

    print_passwords();

    return 0;
}