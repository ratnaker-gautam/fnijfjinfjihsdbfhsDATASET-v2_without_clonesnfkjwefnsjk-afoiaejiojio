//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

// Global variables
char passwords[MAX_PASSWORDS][50];
int attempts[MAX_PASSWORDS];
int current_password = 0;

void init_passwords() {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i][0] = '\0';
        attempts[i] = 0;
    }
}

void add_password(const char *password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(password, passwords[i]) == 0) {
            break;
        }
    }
    if (i == MAX_PASSWORDS) {
        printf("Password already in use. Please choose a different one.\n");
        return;
    }
    strcpy(passwords[i], password);
    attempts[i] = 0;
}

void login(const char *username, const char *password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(password, passwords[i]) == 0) {
            break;
        }
    }
    if (i == MAX_PASSWORDS) {
        printf("Invalid password. Please try again.\n");
        return;
    }
    if (attempts[i] >= MAX_ATTEMPTS) {
        printf("Too many attempts. Please wait before trying again.\n");
        return;
    }
    attempts[i]++;
    printf("Welcome, %s! You have %d attempts left.\n", username, attempts[i]);
}

void change_password(const char *old_password, const char *new_password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(old_password, passwords[i]) == 0) {
            break;
        }
    }
    if (i == MAX_PASSWORDS) {
        printf("Invalid old password. Please try again.\n");
        return;
    }
    strcpy(passwords[i], new_password);
    attempts[i] = 0;
    printf("New password set successfully! You have %d attempts left.\n", attempts[i]);
}

int main() {
    init_passwords();
    while (1) {
        printf("Welcome to the password manager!\n");
        char username[50];
        char password[50];
        printf("Enter your username: ");
        fgets(username, 50, stdin);
        printf("Enter your password: ");
        fgets(password, 50, stdin);
        login(username, password);
    }
    return 0;
}