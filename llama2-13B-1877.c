//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

// Structure to store password information
struct password {
    char *username;
    char *password;
    int attempts;
};

// Function to generate a random password
void generate_password(struct password *password) {
    int i, j;
    char password_chars[] = "abcdefghijklmnopqrstuvwxyz";

    for (i = 0; i < 10; i++) {
        password->password[i] = password_chars[rand() % strlen(password_chars)];
    }

    password->attempts = 0;
}

// Function to check if the password is correct
int check_password(struct password *password, char *input_password) {
    int i;

    for (i = 0; i < strlen(password->password); i++) {
        if (password->password[i] != input_password[i]) {
            return 0;
        }
    }

    return 1;
}

// Function to handle password attempts
void handle_attempts(struct password *password, char *input_password) {
    if (check_password(password, input_password)) {
        printf("Password correct! Welcome, %s!\n", password->username);
    } else {
        password->attempts++;

        if (password->attempts >= MAX_ATTEMPTS) {
            printf("Too many attempts! Password incorrect...\n");
            exit(1);
        }

        printf("Incorrect password. Try again...\n");
        handle_attempts(password, input_password);
    }
}

int main() {
    struct password passwords[MAX_PASSWORDS];
    int i;

    // Generate random passwords for each user
    for (i = 0; i < MAX_PASSWORDS; i++) {
        generate_password(&passwords[i]);
    }

    // Loop until all passwords are correct
    for (i = 0; i < MAX_PASSWORDS; i++) {
        char input_password[10];

        printf("User %d: Enter your password: ", i + 1);
        fgets(input_password, 10, stdin);

        handle_attempts(&passwords[i], input_password);
    }

    return 0;
}