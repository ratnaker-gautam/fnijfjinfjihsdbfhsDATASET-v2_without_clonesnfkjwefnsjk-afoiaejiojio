//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Cyberpunk
// C Password Strength Checker

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 20
#define MIN_PASSWORD_LENGTH 8
#define MAX_ATTEMPTS 3

// Function to check password strength
int check_password_strength(char *password) {
    int length = strlen(password);
    int lowercase_count = 0;
    int uppercase_count = 0;
    int digit_count = 0;
    int special_count = 0;

    // Check for lowercase letters
    for (int i = 0; i < length; i++) {
        if (isalpha(password[i]) && islower(password[i])) {
            lowercase_count++;
        }
    }

    // Check for uppercase letters
    for (int i = 0; i < length; i++) {
        if (isalpha(password[i]) && isupper(password[i])) {
            uppercase_count++;
        }
    }

    // Check for digits
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            digit_count++;
        }
    }

    // Check for special characters
    for (int i = 0; i < length; i++) {
        if (!isalpha(password[i]) &&!isdigit(password[i])) {
            special_count++;
        }
    }

    // Check if password meets minimum requirements
    if (length < MIN_PASSWORD_LENGTH) {
        return -1;
    }

    // Check for complexity
    if (lowercase_count == 0 || uppercase_count == 0 || digit_count == 0 || special_count == 0) {
        return -2;
    }

    // Password is strong enough
    return 0;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int attempts = 0;

    // Get password from user
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password[strcspn(password, "\n")] = '\0';

    // Check password strength
    int result = check_password_strength(password);
    if (result == -1) {
        printf("Password must be at least %d characters long.\n", MIN_PASSWORD_LENGTH);
    } else if (result == -2) {
        printf("Password must contain at least one lowercase letter, one uppercase letter, one digit, and one special character.\n");
    } else {
        printf("Password is strong enough.\n");
    }

    return 0;
}