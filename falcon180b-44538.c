//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100

// Function to check if the password is strong enough
int is_password_strong(char* password) {
    int length = strlen(password);
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_char = 0;

    // Check for uppercase letter
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
            break;
        }
    }

    // Check for lowercase letter
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            has_lowercase = 1;
            break;
        }
    }

    // Check for number
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_number = 1;
            break;
        }
    }

    // Check for special character
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            has_special_char = 1;
            break;
        }
    }

    // Password must be at least 8 characters long
    if (length < 8) {
        return 0;
    }

    // Password must contain at least one uppercase letter, one lowercase letter, one number, and one special character
    if (!has_uppercase ||!has_lowercase ||!has_number ||!has_special_char) {
        return 0;
    }

    return 1;
}

int main() {
    char password[MAX_LENGTH];

    // Get password from user
    printf("Enter password: ");
    fgets(password, MAX_LENGTH, stdin);

    // Remove newline character from input
    password[strcspn(password, "\n")] = '\0';

    // Check password strength
    if (is_password_strong(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}