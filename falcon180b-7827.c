//Falcon-180B DATASET v1.0 Category: Password management ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_PASSWORDS 10
#define PASSWORD_LENGTH 32

typedef struct {
    char password[PASSWORD_LENGTH];
    bool used;
} Password;

Password passwords[MAX_PASSWORDS];
int numPasswords = 0;

void generatePassword(Password *password) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        password->password[i] = charset[rand() % strlen(charset)];
    }
    password->used = false;
}

Password* getPassword() {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (!passwords[i].used) {
            passwords[i].used = true;
            return &passwords[i];
        }
    }
    return NULL;
}

void printPasswords() {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].used) {
            printf("Password %d: %s\n", i+1, passwords[i].password);
        }
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        generatePassword(&passwords[i]);
    }
    int choice;
    do {
        printf("1. Generate a new password\n");
        printf("2. Print passwords\n");
        printf("3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                Password *newPassword = getPassword();
                if (newPassword!= NULL) {
                    printf("New password: %s\n", newPassword->password);
                } else {
                    printf("No more passwords available.\n");
                }
                break;
            case 2:
                printPasswords();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);
    return 0;
}