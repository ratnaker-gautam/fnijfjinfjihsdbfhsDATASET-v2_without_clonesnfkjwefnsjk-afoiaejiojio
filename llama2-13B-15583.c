//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LEN 100
#define CHAR_SET "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz"

int main() {
    srand(time(NULL));
    char password[MAX_LEN];
    char guess[MAX_LEN];
    int attempts = 0;

    printf("Welcome to the Automated Password Generator!\n");

    // Generate a random password
    for (int i = 0; i < MAX_LEN; i++) {
        password[i] = CHAR_SET[rand() % strlen(CHAR_SET)];
    }

    // Print the generated password
    printf("Generated password: %s\n", password);

    // Prompt the user to guess the password
    printf("Please enter your guess: ");
    fgets(guess, MAX_LEN, stdin);

    // Check if the user's guess is correct
    if (strcmp(password, guess) == 0) {
        printf("Correct! The password is %s\n", password);
    } else {
        attempts++;
        printf("Incorrect. You have %d remaining attempts.\n", attempts);

        // Generate a new random password if the user runs out of attempts
        if (attempts == MAX_LEN) {
            generate_password();
        }
    }

    return 0;
}

void generate_password() {
    char new_password[MAX_LEN];

    // Generate a new random password
    for (int i = 0; i < MAX_LEN; i++) {
        new_password[i] = CHAR_SET[rand() % strlen(CHAR_SET)];
    }

    // Print the new password
    printf("New password: %s\n", new_password);
}