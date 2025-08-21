//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

struct password {
    char *username;
    char *password;
};

struct password passwords[MAX_PASSWORDS];
int attempts[MAX_ATTEMPTS];
int current_attempt = 0;

void init_passwords() {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].username = NULL;
        passwords[i].password = NULL;
    }
}

void add_password(char *username, char *password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].username == NULL || passwords[i].password == NULL) {
            break;
        }
    }
    if (i == MAX_PASSWORDS) {
        printf("Oh no! You've reached the maximum number of passwords!\n");
        return;
    }
    passwords[i].username = username;
    passwords[i].password = password;
}

void login(char *username, char *password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].username == username && passwords[i].password == password) {
            printf("Success! You've logged in successfully!\n");
            return;
        }
    }
    printf("Oops! Incorrect username or password. Try again!\n");
}

int main() {
    init_passwords();
    char username[50];
    char password[50];

    do {
        printf("Enter your username: ");
        fgets(username, 50, stdin);
        printf("Enter your password: ");
        fgets(password, 50, stdin);
        login(username, password);
    } while (current_attempt < MAX_ATTEMPTS && strlen(password) < 8);

    if (current_attempt == MAX_ATTEMPTS) {
        printf("Oh no! You've reached the maximum number of attempts!\n");
    }

    return 0;
}