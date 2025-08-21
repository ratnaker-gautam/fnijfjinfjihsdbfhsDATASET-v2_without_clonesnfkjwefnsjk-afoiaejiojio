//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: expert-level
/*
 * Password Strength Checker
 *
 * This program checks the strength of a given password and provides a score
 * based on the number of characters, uppercase letters, lowercase letters,
 * numbers, and special characters.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LEN 32

/*
 * Function to check the strength of a password
 *
 * @param password The password to check
 * @return The score of the password, ranging from 0 to 100
 */
int check_password_strength(const char *password) {
    int score = 0;

    // Check for at least 8 characters
    if (strlen(password) >= 8) {
        score += 25;
    }

    // Check for at least one uppercase letter
    if (strpbrk(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ")) {
        score += 25;
    }

    // Check for at least one lowercase letter
    if (strpbrk(password, "abcdefghijklmnopqrstuvwxyz")) {
        score += 25;
    }

    // Check for at least one number
    if (strpbrk(password, "0123456789")) {
        score += 25;
    }

    // Check for at least one special character
    if (strpbrk(password, "!@#$%^&*()_+-=[]{}|;':\"<>,./?")) {
        score += 25;
    }

    // Return the score
    return score;
}

int main(void) {
    char password[MAX_PASSWORD_LEN];

    printf("Enter a password: ");
    scanf("%31s", password);

    printf("Password strength: %d%%\n", check_password_strength(password));

    return 0;
}