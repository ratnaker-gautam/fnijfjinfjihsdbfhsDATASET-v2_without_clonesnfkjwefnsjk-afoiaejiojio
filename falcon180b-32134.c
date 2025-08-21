//Falcon-180B DATASET v1.0 Category: Password management ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define PASSWORD_LENGTH 50

typedef struct {
    char name[50];
    char password[PASSWORD_LENGTH];
} Password;

Password passwords[MAX_PASSWORDS];
int numPasswords = 0;

void addPassword(char* name, char* password) {
    if (numPasswords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    strcpy(passwords[numPasswords].name, name);
    strcpy(passwords[numPasswords].password, password);
    numPasswords++;
}

void printPasswords() {
    printf("Passwords:\n");
    for (int i = 0; i < numPasswords; i++) {
        printf("%s: %s\n", passwords[i].name, passwords[i].password);
    }
}

void deletePassword(char* name) {
    for (int i = 0; i < numPasswords; i++) {
        if (strcmp(passwords[i].name, name) == 0) {
            memset(passwords[i].name, 0, sizeof(passwords[i].name));
            memset(passwords[i].password, 0, sizeof(passwords[i].password));
            numPasswords--;
            printf("Password deleted.\n");
            break;
        }
    }
}

void changePassword(char* oldName, char* newName, char* newPassword) {
    for (int i = 0; i < numPasswords; i++) {
        if (strcmp(passwords[i].name, oldName) == 0) {
            strcpy(passwords[i].name, newName);
            strcpy(passwords[i].password, newPassword);
            printf("Password changed.\n");
            break;
        }
    }
}

int main() {
    addPassword("example", "password");
    addPassword("test", "test123");
    printPasswords();
    deletePassword("example");
    printPasswords();
    changePassword("test", "newTest", "newPassword123");
    printPasswords();

    return 0;
}