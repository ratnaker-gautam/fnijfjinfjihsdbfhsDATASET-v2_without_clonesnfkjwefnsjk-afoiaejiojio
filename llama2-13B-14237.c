//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define PASSWORD_LENGTH 20
#define MAX_ATTEMPTS 3

struct user {
    char name[50];
    char password[PASSWORD_LENGTH];
};

struct user users[] = {
    {"Alice", "alicepassword"},
    {"Bob", "bobpassword"},
    {"Charlie", "charliepassword"}
};

int main() {
    int i, attempts = 0;

    // Print intro message
    printf("Welcome to the password manager! Please enter your name and password to access your account:\n");

    // Loop until correct password is entered
    while (1) {
        // Prompt user for name and password
        printf("Enter your name: ");
        fgets(users[0].name, 50, stdin);
        printf("Enter your password: ");
        fgets(users[0].password, PASSWORD_LENGTH, stdin);

        // Check if password is correct
        for (i = 0; i < sizeof(users) / sizeof(struct user); i++) {
            if (strcmp(users[i].password, users[0].password) == 0) {
                break;
            }
        }

        // Increment attempts if incorrect password entered
        if (i == sizeof(users) / sizeof(struct user)) {
            attempts++;
            printf("Incorrect password! You have %d attempts remaining.\n", attempts);
        }

        // Display error message if maximum attempts reached
        if (attempts >= MAX_ATTEMPTS) {
            printf("Too many incorrect attempts! Your account has been locked.\n");
            break;
        }
    }

    // Print success message if correct password entered
    if (i < sizeof(users) / sizeof(struct user)) {
        printf("Welcome, %s! You have successfully accessed your account.\n", users[0].name);
    }

    return 0;
}