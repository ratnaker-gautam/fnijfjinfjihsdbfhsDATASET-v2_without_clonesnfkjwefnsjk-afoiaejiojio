//Falcon-180B DATASET v1.0 Category: Password management ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 50
#define MAX_PASSWORD_LENGTH 50
#define MAX_USERNAME_LENGTH 50

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} PasswordEntry;

void addPassword(PasswordEntry* passwords, int numPasswords, char* username, char* password) {
    if (numPasswords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    strcpy(passwords[numPasswords].username, username);
    strcpy(passwords[numPasswords].password, password);

    numPasswords++;
}

void removePassword(PasswordEntry* passwords, int numPasswords, char* username) {
    int i;
    for (i = 0; i < numPasswords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            memmove(&passwords[i], &passwords[i + 1], sizeof(PasswordEntry) * (numPasswords - i - 1));
            numPasswords--;
            break;
        }
    }
}

void changePassword(PasswordEntry* passwords, int numPasswords, char* oldUsername, char* newUsername, char* newPassword) {
    int i;
    for (i = 0; i < numPasswords; i++) {
        if (strcmp(passwords[i].username, oldUsername) == 0) {
            strcpy(passwords[i].username, newUsername);
            strcpy(passwords[i].password, newPassword);
            break;
        }
    }
}

void printPasswords(PasswordEntry* passwords, int numPasswords) {
    int i;
    for (i = 0; i < numPasswords; i++) {
        printf("Username: %s\nPassword: %s\n", passwords[i].username, passwords[i].password);
    }
}

int main() {
    PasswordEntry passwords[MAX_PASSWORDS];
    int numPasswords = 0;

    addPassword(passwords, numPasswords, "example1", "password1");
    addPassword(passwords, numPasswords, "example2", "password2");
    addPassword(passwords, numPasswords, "example3", "password3");

    printPasswords(passwords, numPasswords);

    removePassword(passwords, numPasswords, "example2");

    printPasswords(passwords, numPasswords);

    changePassword(passwords, numPasswords, "example1", "newExample1", "newPassword1");

    printPasswords(passwords, numPasswords);

    return 0;
}