//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

struct password {
    char *name;
    char *password;
};

struct password passwords[MAX_PASSWORDS] = {
    {"Brave", "Strong123"},
    {"Fearless", "Unbreakable"},
    {"Courageous", "Invincible"},
    {"Valiant", "Unstoppable"},
    {"Gallant", "Unbreakable"},
    {"Heroic", "Indestructible"},
    {"Chivalrous", "Untouchable"},
    {"Vigilant", "Unbeatable"},
    {"Intrepid", "Unconquerable"}
};

int main() {
    int i, attempts = 0;
    char user_input[100];

    printf("Welcome to the Brave Password Manager!\n");

    while (1) {
        printf("Enter the name of the password you want to access: ");
        fgets(user_input, 100, stdin);

        for (i = 0; i < MAX_PASSWORDS; i++) {
            if (strcmp(user_input, passwords[i].name) == 0) {
                printf("Enter the password for %s: ", passwords[i].name);
                char password[100];
                fgets(password, 100, stdin);

                if (strcmp(password, passwords[i].password) == 0) {
                    printf("Correct password! You have accessed %s's password.\n", passwords[i].name);
                    break;
                } else {
                    printf("Incorrect password. You have %d attempts left.\n", attempts);
                    attempts++;
                }

                if (attempts >= MAX_ATTEMPTS) {
                    printf("You have exceeded the maximum number of attempts. Goodbye!");
                    break;
                }
            }
        }

        if (i == MAX_PASSWORDS) {
            printf("Invalid password. Please try again.");
        }
    }

    return 0;
}