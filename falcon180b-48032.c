//Falcon-180B DATASET v1.0 Category: Password management ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int length;
} Password;

void generatePassword(Password* password) {
    char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int length = rand() % 16 + 8;
    password->length = length;

    for (int i = 0; i < length; i++) {
        password->password[i] = chars[rand() % strlen(chars)];
    }

    password->password[length] = '\0';
}

int main() {
    Password passwords[MAX_PASSWORDS];
    int numPasswords = 0;

    while (numPasswords < MAX_PASSWORDS) {
        Password password;
        generatePassword(&password);

        int found = 0;
        for (int i = 0; i < numPasswords; i++) {
            if (strcmp(passwords[i].password, password.password) == 0) {
                found = 1;
                break;
            }
        }

        if (!found) {
            strcpy(passwords[numPasswords].password, password.password);
            numPasswords++;
        }
    }

    for (int i = 0; i < numPasswords; i++) {
        printf("Password %d: %s\n", i + 1, passwords[i].password);
    }

    return 0;
}