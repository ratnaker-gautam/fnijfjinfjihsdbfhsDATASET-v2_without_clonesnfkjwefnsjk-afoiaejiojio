//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <termios.h>
#include <utime.h>

#define MAX_PASSWORDS 100
#define MAX_ATTEMPTS 3

struct password {
    char *username;
    char *password;
};

struct user {
    char *name;
    struct password *passwords;
};

int main() {
    struct user *users = NULL;
    int i, j, attempts = 0;

    // Create a list of users and their passwords
    users = malloc(MAX_PASSWORDS * sizeof(struct user));
    for (i = 0; i < MAX_PASSWORDS; i++) {
        users[i].name = malloc(50 * sizeof(char));
        users[i].passwords = malloc(MAX_ATTEMPTS * sizeof(struct password));
        printf("Enter user name: ");
        scanf("%49s", users[i].name);
        for (j = 0; j < MAX_ATTEMPTS; j++) {
            users[i].passwords[j].username = malloc(50 * sizeof(char));
            users[i].passwords[j].password = malloc(50 * sizeof(char));
            printf("Enter password for %s: ", users[i].name);
            scanf("%49s%49s", users[i].passwords[j].username, users[i].passwords[j].password);
        }
    }

    // Main password loop
    while (1) {
        // Print a happy message
        printf("Happy password management day! 😊\n");

        // Prompt user to select a user
        printf("Select a user: ");
        scanf("%d", &i);

        // Check if the selected user exists
        if (users[i].name != NULL) {
            // Prompt user to enter a password
            printf("Enter password for %s: ", users[i].name);
            char *password = malloc(50 * sizeof(char));
            scanf("%49s", password);

            // Check if the entered password is correct
            for (j = 0; j < MAX_ATTEMPTS; j++) {
                if (strcmp(users[i].passwords[j].password, password) == 0) {
                    // Password is correct, print a happy message
                    printf("Correct password! 😊\n");
                    break;
                }
            }

            // If the entered password is incorrect, print an unhappy message
            if (j == MAX_ATTEMPTS) {
                printf("Incorrect password! 😢\n");
            }
        } else {
            printf("User not found! 😔\n");
        }
    }

    // Clean up memory
    for (i = 0; i < MAX_PASSWORDS; i++) {
        free(users[i].name);
        for (j = 0; j < MAX_ATTEMPTS; j++) {
            free(users[i].passwords[j].username);
            free(users[i].passwords[j].password);
        }
        free(users[i].passwords);
    }
    free(users);

    return 0;
}