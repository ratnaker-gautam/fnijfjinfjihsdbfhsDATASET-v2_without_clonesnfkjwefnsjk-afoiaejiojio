//GEMINI-pro DATASET v1.0 Category: Password management ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100

typedef struct {
    char username[50];
    char password[50];
} Password;

Password passwords[MAX_PASSWORDS];
int numPasswords = 0;

void addPassword(char *username, char *password) {
    if (numPasswords >= MAX_PASSWORDS) {
        printf("Error: Password list is full.\n");
        return;
    }

    strcpy(passwords[numPasswords].username, username);
    strcpy(passwords[numPasswords].password, password);
    numPasswords++;
}

int findPassword(char *username) {
    for (int i = 0; i < numPasswords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            return i;
        }
    }

    return -1;
}

void printPassword(char *username) {
    int index = findPassword(username);
    if (index == -1) {
        printf("Error: Password not found.\n");
        return;
    }

    printf("Password for %s: %s\n", passwords[index].username, passwords[index].password);
}

int main() {
    // Add some sample passwords
    addPassword("admin", "password");
    addPassword("user1", "mypassword");
    addPassword("user2", "secret");

    // Print the password for a user
    printPassword("user1");

    return 0;
}