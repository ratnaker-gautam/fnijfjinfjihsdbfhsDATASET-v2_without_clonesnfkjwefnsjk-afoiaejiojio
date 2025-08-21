//GEMINI-pro DATASET v1.0 Category: Password management ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 256

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    char website[MAX_PASSWORD_LENGTH];
    char username[MAX_PASSWORD_LENGTH];
} Password;

Password passwords[MAX_PASSWORDS];
int numPasswords = 0;

void addPassword(char *password, char *website, char *username) {
    if (numPasswords == MAX_PASSWORDS) {
        printf("Error: Password database is full.\n");
        return;
    }

    strcpy(passwords[numPasswords].password, password);
    strcpy(passwords[numPasswords].website, website);
    strcpy(passwords[numPasswords].username, username);

    numPasswords++;
}

void printPasswords() {
    for (int i = 0; i < numPasswords; i++) {
        printf("%s,%s,%s\n", passwords[i].website, passwords[i].username, passwords[i].password);
    }
}

void searchPasswords(char *website) {
    for (int i = 0; i < numPasswords; i++) {
        if (strcmp(passwords[i].website, website) == 0) {
            printf("%s,%s,%s\n", passwords[i].website, passwords[i].username, passwords[i].password);
        }
    }
}

int main() {
    addPassword("password1", "website1", "username1");
    addPassword("password2", "website2", "username2");
    addPassword("password3", "website3", "username3");

    printPasswords();

    searchPasswords("website2");

    return 0;
}