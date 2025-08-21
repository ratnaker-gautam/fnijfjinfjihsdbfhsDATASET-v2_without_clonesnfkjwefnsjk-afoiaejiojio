//Falcon-180B DATASET v1.0 Category: Password management ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int length;
} Password;

Password passwords[MAX_PASSWORDS];
int numPasswords = 0;

void addPassword(char *newPassword) {
    if (numPasswords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    int length = strlen(newPassword);
    if (length > MAX_PASSWORD_LENGTH) {
        printf("Error: Password too long.\n");
        return;
    }

    strcpy(passwords[numPasswords].password, newPassword);
    passwords[numPasswords].length = length;
    numPasswords++;

    printf("Password added successfully.\n");
}

void removePassword(char *passwordToRemove) {
    int i;
    for (i = 0; i < numPasswords; i++) {
        if (strcmp(passwords[i].password, passwordToRemove) == 0) {
            memset(passwords[i].password, '\0', MAX_PASSWORD_LENGTH);
            numPasswords--;
            printf("Password removed successfully.\n");
            return;
        }
    }

    printf("Password not found.\n");
}

void listPasswords() {
    if (numPasswords == 0) {
        printf("No passwords found.\n");
        return;
    }

    printf("Passwords:\n");
    int i;
    for (i = 0; i < numPasswords; i++) {
        printf("%d. %s\n", i+1, passwords[i].password);
    }
}

int main() {
    addPassword("password123");
    addPassword("qwertyuiop");
    listPasswords();
    removePassword("password123");
    listPasswords();

    return 0;
}