//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: complete
/*
 * C Password Strength Checker
 *
 * A simple program to check the strength of a given password.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to check the password strength
int check_password_strength(char *password) {
    int score = 0;

    // Check if the password is at least 8 characters long
    if (strlen(password) >= 8) {
        score++;
    }

    // Check if the password contains at least 1 digit
    if (strchr(password, '0') || strchr(password, '1') ||
        strchr(password, '2') || strchr(password, '3') ||
        strchr(password, '4') || strchr(password, '5') ||
        strchr(password, '6') || strchr(password, '7') ||
        strchr(password, '8') || strchr(password, '9')) {
        score++;
    }

    // Check if the password contains at least 1 special character
    if (strchr(password, '!') || strchr(password, '@') ||
        strchr(password, '#') || strchr(password, '$') ||
        strchr(password, '%') || strchr(password, '^') ||
        strchr(password, '&') || strchr(password, '*') ||
        strchr(password, '-') || strchr(password, '+') ||
        strchr(password, '=') || strchr(password, '?') ||
        strchr(password, '/') || strchr(password, '>') ||
        strchr(password, '<') || strchr(password, '~') ||
        strchr(password, '`') || strchr(password, ':') ||
        strchr(password, ';') || strchr(password, ']') ||
        strchr(password, '[')) {
        score++;
    }

    // Check if the password contains at least 1 uppercase letter
    if (strchr(password, 'A') || strchr(password, 'B') ||
        strchr(password, 'C') || strchr(password, 'D') ||
        strchr(password, 'E') || strchr(password, 'F') ||
        strchr(password, 'G') || strchr(password, 'H') ||
        strchr(password, 'I') || strchr(password, 'J') ||
        strchr(password, 'K') || strchr(password, 'L') ||
        strchr(password, 'M') || strchr(password, 'N') ||
        strchr(password, 'O') || strchr(password, 'P') ||
        strchr(password, 'Q') || strchr(password, 'R') ||
        strchr(password, 'S') || strchr(password, 'T') ||
        strchr(password, 'U') || strchr(password, 'V') ||
        strchr(password, 'W') || strchr(password, 'X') ||
        strchr(password, 'Y') || strchr(password, 'Z')) {
        score++;
    }

    // Check if the password contains at least 1 lowercase letter
    if (strchr(password, 'a') || strchr(password, 'b') ||
        strchr(password, 'c') || strchr(password, 'd') ||
        strchr(password, 'e') || strchr(password, 'f') ||
        strchr(password, 'g') || strchr(password, 'h') ||
        strchr(password, 'i') || strchr(password, 'j') ||
        strchr(password, 'k') || strchr(password, 'l') ||
        strchr(password, 'm') || strchr(password, 'n') ||
        strchr(password, 'o') || strchr(password, 'p') ||
        strchr(password, 'q') || strchr(password, 'r') ||
        strchr(password, 's') || strchr(password, 't') ||
        strchr(password, 'u') || strchr(password, 'v') ||
        strchr(password, 'w') || strchr(password, 'x') ||
        strchr(password, 'y') || strchr(password, 'z')) {
        score++;
    }

    // Check if the password contains at least 1 space
    if (strchr(password, ' ')) {
        score--;
    }

    // Check if the password contains at least 1 consecutive character
    if (strchr(password, 'a') && strchr(password, 'b') &&
        strchr(password, 'c') && strchr(password, 'd') &&
        strchr(password, 'e') && strchr(password, 'f') &&
        strchr(password, 'g') && strchr(password, 'h') &&
        strchr(password, 'i') && strchr(password, 'j') &&
        strchr(password, 'k') && strchr(password, 'l') &&
        strchr(password, 'm') && strchr(password, 'n') &&
        strchr(password, 'o') && strchr(password, 'p') &&
        strchr(password, 'q') && strchr(password, 'r') &&
        strchr(password, 's') && strchr(password, 't') &&
        strchr(password, 'u') && strchr(password, 'v') &&
        strchr(password, 'w') && strchr(password, 'x') &&
        strchr(password, 'y') && strchr(password, 'z')) {
        score--;
    }

    // Return the score
    return score;
}

// Main function
int main() {
    // Get the password from the user
    char password[100];
    printf("Enter your password: ");
    scanf("%s", password);

    // Check the password strength
    int score = check_password_strength(password);

    // Print the password strength
    if (score < 3) {
        printf("Your password is weak.\n");
    } else if (score < 5) {
        printf("Your password is medium.\n");
    } else {
        printf("Your password is strong.\n");
    }

    return 0;
}