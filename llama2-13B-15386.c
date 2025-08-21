//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

// Global variables
char passwords[MAX_PASSWORDS][50];
int attempts[MAX_PASSWORDS];

void init_passwords() {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i][0] = '\0';
        attempts[i] = 0;
    }
}

void add_password(char *password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i], password) == 0) {
            break;
        }
    }
    if (i == MAX_PASSWORDS) {
        printf("Password already exists! Please choose a different one.\n");
        return;
    }
    strcpy(passwords[i], password);
    attempts[i] = 0;
}

void login(char *password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i], password) == 0) {
            break;
        }
    }
    if (i == MAX_PASSWORDS) {
        printf("Invalid password! Please try again.\n");
        return;
    }
    if (attempts[i] >= MAX_ATTEMPTS) {
        printf("Too many attempts! Please try again later.\n");
        return;
    }
    attempts[i]++;
    printf("Logged in successfully as %s\n", passwords[i]);
}

int main() {
    init_passwords();

    char password[50];
    printf("Enter your password: ");
    fgets(password, 50, stdin);

    login(password);

    return 0;
}