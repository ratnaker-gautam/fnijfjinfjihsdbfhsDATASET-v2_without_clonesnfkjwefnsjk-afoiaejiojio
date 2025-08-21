//Falcon-180B DATASET v1.0 Category: Password management ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 10
#define MAX_PASSWORD_LENGTH 50

struct Password {
    char site[MAX_PASSWORD_LENGTH];
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
};

void addPassword(struct Password* passwords, int numPasswords, char* site, char* username, char* password) {
    if (numPasswords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    strcpy(passwords[numPasswords].site, site);
    strcpy(passwords[numPasswords].username, username);
    strcpy(passwords[numPasswords].password, password);

    numPasswords++;
}

void printPasswords(struct Password* passwords, int numPasswords) {
    printf("Sites:\n");
    for (int i = 0; i < numPasswords; i++) {
        printf("%s\n", passwords[i].site);
    }

    printf("\nUsernames:\n");
    for (int i = 0; i < numPasswords; i++) {
        printf("%s\n", passwords[i].username);
    }

    printf("\nPasswords:\n");
    for (int i = 0; i < numPasswords; i++) {
        printf("%s\n", passwords[i].password);
    }
}

int main() {
    struct Password passwords[MAX_PASSWORDS];
    int numPasswords = 0;

    addPassword(passwords, numPasswords, "Google", "johndoe@gmail.com", "password123");
    addPassword(passwords, numPasswords, "Facebook", "johndoe", "password123");
    addPassword(passwords, numPasswords, "Twitter", "johndoe", "password123");

    printPasswords(passwords, numPasswords);

    return 0;
}