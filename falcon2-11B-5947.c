//Falcon2-11B DATASET v1.0 Category: Password management ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 30

typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} Password;

typedef struct {
    Password passwords[MAX_PASSWORDS];
    int numPasswords;
} PasswordManager;

void addPassword(PasswordManager* manager, const char* username, const char* password) {
    if (manager->numPasswords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    Password newPassword = {.username = username,.password = password };
    strcpy(manager->passwords[manager->numPasswords].username, username);
    strcpy(manager->passwords[manager->numPasswords].password, password);
    manager->numPasswords++;
}

void deletePassword(PasswordManager* manager, const char* username) {
    int i;
    for (i = 0; i < manager->numPasswords; i++) {
        if (strcmp(manager->passwords[i].username, username) == 0) {
            strcpy(manager->passwords[i].username, "");
            strcpy(manager->passwords[i].password, "");
            manager->numPasswords--;
            break;
        }
    }
}

void displayPasswords(PasswordManager* manager) {
    int i;
    for (i = 0; i < manager->numPasswords; i++) {
        printf("%s: %s\n", manager->passwords[i].username, manager->passwords[i].password);
    }
}

int main() {
    PasswordManager manager;
    manager.numPasswords = 0;

    addPassword(&manager, "John", "password1");
    addPassword(&manager, "Alice", "password2");
    addPassword(&manager, "Bob", "password3");

    displayPasswords(&manager);

    deletePassword(&manager, "John");

    displayPasswords(&manager);

    return 0;
}