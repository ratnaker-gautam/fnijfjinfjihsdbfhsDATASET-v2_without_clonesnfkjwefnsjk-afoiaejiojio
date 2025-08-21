//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to check if a character is an alphabet or not
bool is_alphabet(char c) {
    return (isalpha(c) != 0);
}

// Function to check if a character is a digit or not
bool is_digit(char c) {
    return (isdigit(c) != 0);
}

// Function to check if a character is a special character or not
bool is_special(char c) {
    return (strchr("!@#$%^&*()_+-=[]{};:,.<>\\|/~`", c) != NULL);
}

// Function to calculate the length of the password
int password_length(char *password) {
    int len = 0;
    while (password[len] != '\0') {
        len++;
    }
    return len;
}

// Function to check the password strength
bool check_password_strength(char *password) {
    int length = password_length(password);
    int num_digits = 0;
    int num_special_chars = 0;
    int num_alphabets = 0;

    for (int i = 0; i < length; i++) {
        if (is_digit(password[i])) {
            num_digits++;
        } else if (is_alphabet(password[i])) {
            num_alphabets++;
        } else if (is_special(password[i])) {
            num_special_chars++;
        }
    }

    // At least one digit, one special character and one alphabet is required
    if (num_digits < 1 || num_special_chars < 1 || num_alphabets < 1) {
        return false;
    }

    // Check for additional complexity rules
    if (length < 8) {
        return false;
    }

    if (num_digits < 2 || num_special_chars < 2 || num_alphabets < length/2) {
        return false;
    }

    return true;
}

int main() {
    char password[100];
    printf("Enter your password: ");
    scanf("%s", password);

    if (check_password_strength(password)) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak!\n");
        printf("Consider adding more digits, special characters, and alphabets to make it stronger.\n");
    }

    return 0;
}