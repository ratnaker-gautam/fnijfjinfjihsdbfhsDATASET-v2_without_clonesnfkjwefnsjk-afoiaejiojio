//Falcon-180B DATASET v1.0 Category: Password management ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORDS 1000
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char* username, char* password) {
    strncpy(passwords[num_passwords].username, username, MAX_PASSWORD_LENGTH);
    strncpy(passwords[num_passwords].password, password, MAX_PASSWORD_LENGTH);
    num_passwords++;
}

void delete_password(int index) {
    for (int i = index; i < num_passwords-1; i++) {
        strncpy(passwords[i].username, passwords[i+1].username, MAX_PASSWORD_LENGTH);
        strncpy(passwords[i].password, passwords[i+1].password, MAX_PASSWORD_LENGTH);
    }
    num_passwords--;
}

void print_passwords() {
    for (int i = 0; i < num_passwords; i++) {
        printf("Username: %s\nPassword: %s\n", passwords[i].username, passwords[i].password);
    }
}

int main() {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to Password Manager!\n");
    printf("Enter a username and password to add:\n");
    fgets(username, MAX_PASSWORD_LENGTH, stdin);
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    add_password(username, password);
    printf("Password added successfully!\n");

    printf("Enter a username to delete:\n");
    fgets(username, MAX_PASSWORD_LENGTH, stdin);
    delete_password(0);
    printf("Password deleted successfully!\n");

    printf("Enter a username to view passwords:\n");
    fgets(username, MAX_PASSWORD_LENGTH, stdin);
    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            printf("Username: %s\nPassword: %s\n", passwords[i].username, passwords[i].password);
        }
    }

    return 0;
}