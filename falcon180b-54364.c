//Falcon-180B DATASET v1.0 Category: Password management ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 20
#define MAX_USERNAME_LENGTH 20

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} Password;

void generatePassword(Password *password) {
    int length = rand() % MAX_PASSWORD_LENGTH + 1;
    for (int i = 0; i < length; i++) {
        password->password[i] = rand() % 26 + 'a';
    }
    password->password[length] = '\0';
}

void savePassword(Password *password) {
    FILE *file = fopen("passwords.txt", "a");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }
    fprintf(file, "Username: %s\nPassword: %s\n", password->username, password->password);
    fclose(file);
}

void loadPasswords(Password *passwords) {
    FILE *file = fopen("passwords.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }
    int count = 0;
    while (fscanf(file, "Username: %s\nPassword: %s\n", passwords[count].username, passwords[count].password)!= EOF) {
        count++;
    }
    fclose(file);
}

void printPasswords(Password *passwords) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].username[0]!= '\0') {
            printf("Username: %s\nPassword: %s\n\n", passwords[i].username, passwords[i].password);
        }
    }
}

int main() {
    Password passwords[MAX_PASSWORDS];
    srand(time(NULL));

    for (int i = 0; i < MAX_PASSWORDS; i++) {
        generatePassword(&passwords[i]);
        savePassword(&passwords[i]);
    }

    loadPasswords(passwords);
    printPasswords(passwords);

    return 0;
}