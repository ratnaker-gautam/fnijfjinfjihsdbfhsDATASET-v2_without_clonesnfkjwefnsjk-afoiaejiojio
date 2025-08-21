//Falcon-180B DATASET v1.0 Category: Password management ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 64

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int length;
} Password;

Password passwords[MAX_PASSWORDS];
int numPasswords = 0;

void addPassword(char *password) {
    if (numPasswords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    int length = strlen(password);
    if (length > MAX_PASSWORD_LENGTH) {
        printf("Error: Password too long.\n");
        return;
    }

    strcpy(passwords[numPasswords].password, password);
    passwords[numPasswords].length = length;
    numPasswords++;
}

int findPassword(char *password) {
    int i;
    for (i = 0; i < numPasswords; i++) {
        if (strcmp(passwords[i].password, password) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    char command[80];
    int i;

    // Initialize passwords
    addPassword("password1");
    addPassword("password2");
    addPassword("password3");

    while (1) {
        printf("Enter command (add, remove, find, exit): ");
        scanf("%s", command);

        if (strcmp(command, "add") == 0) {
            printf("Enter password: ");
            scanf("%s", command);
            addPassword(command);
        } else if (strcmp(command, "remove") == 0) {
            printf("Enter password: ");
            scanf("%s", command);
            i = findPassword(command);
            if (i == -1) {
                printf("Password not found.\n");
            } else {
                printf("Password removed.\n");
                numPasswords--;
                for (int j = i; j < numPasswords; j++) {
                    passwords[j] = passwords[j+1];
                }
            }
        } else if (strcmp(command, "find") == 0) {
            printf("Enter password: ");
            scanf("%s", command);
            i = findPassword(command);
            if (i == -1) {
                printf("Password not found.\n");
            } else {
                printf("Password found at index %d.\n", i);
            }
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}