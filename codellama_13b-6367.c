//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: beginner-friendly
/*
 * Password Strength Checker
 *
 * This program checks the strength of a password entered by the user.
 * It checks for the presence of at least one uppercase letter,
 * one lowercase letter, one number, and one special character.
 *
 * The password must be at least 8 characters long.
 */

#include <stdio.h>
#include <string.h>

#define MIN_LENGTH 8
#define UPPERCASE_LETTERS "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define LOWERCASE_LETTERS "abcdefghijklmnopqrstuvwxyz"
#define NUMBERS "0123456789"
#define SPECIAL_CHARACTERS "!@#$%^&*()_+-=[]{}|;':\"<>,./?"

int main() {
    char password[MIN_LENGTH];
    int uppercase_letters = 0, lowercase_letters = 0, numbers = 0, special_characters = 0;

    // Get the password from the user
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    // Check the length of the password
    if (strlen(password) < MIN_LENGTH) {
        printf("Password must be at least %d characters long\n", MIN_LENGTH);
        return 1;
    }

    // Check for at least one uppercase letter
    for (int i = 0; i < strlen(password); i++) {
        if (strchr(UPPERCASE_LETTERS, password[i])) {
            uppercase_letters++;
        }
    }
    if (uppercase_letters == 0) {
        printf("Password must contain at least one uppercase letter\n");
        return 1;
    }

    // Check for at least one lowercase letter
    for (int i = 0; i < strlen(password); i++) {
        if (strchr(LOWERCASE_LETTERS, password[i])) {
            lowercase_letters++;
        }
    }
    if (lowercase_letters == 0) {
        printf("Password must contain at least one lowercase letter\n");
        return 1;
    }

    // Check for at least one number
    for (int i = 0; i < strlen(password); i++) {
        if (strchr(NUMBERS, password[i])) {
            numbers++;
        }
    }
    if (numbers == 0) {
        printf("Password must contain at least one number\n");
        return 1;
    }

    // Check for at least one special character
    for (int i = 0; i < strlen(password); i++) {
        if (strchr(SPECIAL_CHARACTERS, password[i])) {
            special_characters++;
        }
    }
    if (special_characters == 0) {
        printf("Password must contain at least one special character\n");
        return 1;
    }

    printf("Password is valid\n");
    return 0;
}