//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>

#define ASCII_RANGE 128

int main() {
    char password[101] = {0};
    int score = 0;

    printf("Enter your password (max 100 characters): ");
    scanf("%100s", password);

    // Check the length of the password
    if (strlen(password) >= 8) {
        score += 10;
    } else {
        score -= (8 - strlen(password)) * 2;
    }

    // Check for uppercase letters
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') {
            score += 5;
        }
    }

    // Check for lowercase letters
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= 'a' && password[i] <= 'z') {
            score += 5;
        }
    }

    // Check for numbers
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= '0' && password[i] <= '9') {
            score += 10;
        }
    }

    // Check for special characters
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] < ASCII_RANGE && !((password[i] >= '0' && password[i] <= '9') || (password[i] >= 'A' && password[i] <= 'Z') || (password[i] >= 'a' && password[i] <= 'z'))) {
            score += 15;
        }
    }

    // Check for repeated characters
    for (int i = 0; i < strlen(password); i++) {
        for (int j = 0; j < i; j++) {
            if (password[i] == password[j]) {
                score -= 5;
            }
        }
    }

    // Print the score and the corresponding strength level
    printf("Your password score is: %d\n", score);

    if (score <= 0) {
        printf("Your password is very weak.\n");
    } else if (score <= 20) {
        printf("Your password is weak.\n");
    } else if (score <= 40) {
        printf("Your password is moderate.\n");
    } else if (score <= 60) {
        printf("Your password is strong.\n");
    } else {
        printf("Your password is very strong.\n");
    }

    return 0;
}