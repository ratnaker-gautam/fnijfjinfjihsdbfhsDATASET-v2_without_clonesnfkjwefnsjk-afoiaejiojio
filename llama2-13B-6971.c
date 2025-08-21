//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

struct password {
    char *username;
    char *password;
};

struct password passwords[MAX_PASSWORDS] = {
    {"curious", "cat"},
    {"creative", "mouse"},
    {"clever", "fox"},
    {"crazy", "monkey"},
    {"cool", "dude"},
    {"cute", "bunny"},
    {"careful", "turtle"},
    {"calm", "otter"},
    {"cheerful", "parrot"}
};

int main() {
    int i, attempts = 0;
    char username[50], password[50];

    printf("Welcome to the Curious Password Manager!\n");

    while (1) {
        // Prompt user for username and password
        printf("Enter your username: ");
        fgets(username, 50, stdin);
        printf("Enter your password: ");
        fgets(password, 50, stdin);

        // Check if username and password are valid
        for (i = 0; i < MAX_PASSWORDS; i++) {
            if (strcmp(passwords[i].username, username) == 0 &&
                    strcmp(passwords[i].password, password) == 0) {
                printf("Login successful! You are logged in as %s.\n",
                        passwords[i].username);
                break;
            }
        }

        // If no match, display error message and increase attempts
        if (i == MAX_PASSWORDS) {
            attempts++;
            printf("Incorrect username or password. You have %d attempts left.\n",
                    attempts);
            if (attempts >= MAX_ATTEMPTS) {
                printf("Too many incorrect attempts. You have been locked out.\n");
                break;
            }
        }
    }

    return 0;
}