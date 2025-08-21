//Falcon-180B DATASET v1.0 Category: Password management ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int complexity;
} Password;

int generate_password(Password *password) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-=[]{}|;:,.<>/?";
    int charset_len = strlen(charset);
    int password_len = rand() % MAX_PASSWORD_LENGTH + 1;

    for (int i = 0; i < password_len; i++) {
        password->password[i] = charset[rand() % charset_len];
    }

    password->length = password_len;
    password->complexity = rand() % 10;

    return 0;
}

int main() {
    Password passwords[MAX_PASSWORDS];
    int num_passwords = 0;

    while (num_passwords < MAX_PASSWORDS) {
        Password password;
        generate_password(&password);

        int found = 0;
        for (int i = 0; i < num_passwords; i++) {
            if (strcmp(passwords[i].password, password.password) == 0) {
                found = 1;
                break;
            }
        }

        if (!found) {
            strcpy(passwords[num_passwords].password, password.password);
            num_passwords++;
        }
    }

    for (int i = 0; i < num_passwords; i++) {
        printf("Password %d: %s (Length: %d, Complexity: %d)\n", i + 1, passwords[i].password, passwords[i].length, passwords[i].complexity);
    }

    return 0;
}