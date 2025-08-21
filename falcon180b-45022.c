//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 8
#define MIN_LOWER_CASE_CHARS 1
#define MIN_UPPER_CASE_CHARS 1
#define MIN_NUMBER_CHARS 1
#define MIN_SPECIAL_CHARS 1

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int password_length = 0;
    bool has_lower_case = false;
    bool has_upper_case = false;
    bool has_number = false;
    bool has_special_char = false;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password_length = strlen(password);

    // Check password length
    if (password_length < MIN_PASSWORD_LENGTH) {
        printf("Password is too short.\n");
        return 1;
    }

    // Check for lowercase letters
    for (int i = 0; i < password_length; i++) {
        if (islower(password[i])) {
            has_lower_case = true;
            break;
        }
    }

    // Check for uppercase letters
    for (int i = 0; i < password_length; i++) {
        if (isupper(password[i])) {
            has_upper_case = true;
            break;
        }
    }

    // Check for numbers
    for (int i = 0; i < password_length; i++) {
        if (isdigit(password[i])) {
            has_number = true;
            break;
        }
    }

    // Check for special characters
    for (int i = 0; i < password_length; i++) {
        if (!isalnum(password[i])) {
            has_special_char = true;
            break;
        }
    }

    // Check password strength
    if (password_length >= MIN_PASSWORD_LENGTH &&
        has_lower_case && has_upper_case && has_number && has_special_char) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}