//Falcon-180B DATASET v1.0 Category: Password management ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

struct Password {
    char name[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
};

void addPassword(struct Password* passwords, int numPasswords, char* name, char* password) {
    if (numPasswords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    strcpy(passwords[numPasswords].name, name);
    strcpy(passwords[numPasswords].password, password);

    numPasswords++;
}

void deletePassword(struct Password* passwords, int numPasswords, char* name) {
    int i;

    for (i = 0; i < numPasswords; i++) {
        if (strcmp(passwords[i].name, name) == 0) {
            memmove(&passwords[i], &passwords[i+1], (numPasswords - i - 1) * sizeof(struct Password));
            numPasswords--;
            break;
        }
    }
}

void displayPasswords(struct Password* passwords, int numPasswords) {
    int i;

    for (i = 0; i < numPasswords; i++) {
        printf("Name: %s\nPassword: %s\n", passwords[i].name, passwords[i].password);
    }
}

void main() {
    struct Password passwords[MAX_PASSWORDS];
    int numPasswords = 0;

    addPassword(passwords, numPasswords, "Facebook", "mypassword123");
    addPassword(passwords, numPasswords, "Twitter", "twitterpass123");
    addPassword(passwords, numPasswords, "Instagram", "instapass123");

    displayPasswords(passwords, numPasswords);

    deletePassword(passwords, numPasswords, "Twitter");

    displayPasswords(passwords, numPasswords);

    system("pause");
}