//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: grateful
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
    {"grateful", "password1"},
    {"gratitude", "password2"},
    {"thankful", "password3"},
    {"appreciative", "password4"},
    {"acknowledgment", "password5"},
    {"recognition", "password6"},
    {"praiseworthy", "password7"},
    {"commendation", "password8"},
    {"laudable", "password9"},
    {"complimentary", "password10"}
};

int main() {
    int i, j, attempts = 0;
    char username[50];
    char password[50];

    printf("Welcome to the Grateful Password Manager!\n");

    while (1) {
        printf("Enter your username: ");
        fgets(username, 50, stdin);

        for (i = 0; i < MAX_PASSWORDS; i++) {
            if (strcmp(username, passwords[i].username) == 0) {
                break;
            }
        }

        if (i == MAX_PASSWORDS) {
            printf("Invalid username. Please try again.\n");
            attempts++;
            if (attempts >= MAX_ATTEMPTS) {
                break;
            }
            continue;
        }

        printf("Enter your password: ");
        fgets(password, 50, stdin);

        for (j = 0; j < MAX_PASSWORDS; j++) {
            if (strcmp(password, passwords[i].password) == 0) {
                break;
            }
        }

        if (j == MAX_PASSWORDS) {
            printf("Invalid password. Please try again.\n");
            attempts++;
            if (attempts >= MAX_ATTEMPTS) {
                break;
            }
            continue;
        }

        printf("Welcome, %s!\n", username);
        printf("Your password is %s.\n", passwords[i].password);
        break;
    }

    return 0;
}