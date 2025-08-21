//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100 // Maximum length of password

// Function to check if password is strong enough
int check_password_strength(char *password) {
    int length = strlen(password);
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_char = 0;

    // Check for uppercase letters
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
            break;
        }
    }

    // Check for lowercase letters
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            has_lowercase = 1;
            break;
        }
    }

    // Check for numbers
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_number = 1;
            break;
        }
    }

    // Check for special characters
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            has_special_char = 1;
            break;
        }
    }

    // Check password strength
    if (length >= 8 && has_uppercase && has_lowercase && has_number && has_special_char) {
        printf("Password is strong enough.\n");
        return 1;
    } else {
        printf("Password is not strong enough.\n");
        return 0;
    }
}

int main() {
    char password[MAX_LENGTH];

    // Get password from user
    printf("Enter a password: ");
    fgets(password, MAX_LENGTH, stdin);

    // Remove newline character from password
    password[strcspn(password, "\n")] = '\0';

    // Check password strength
    check_password_strength(password);

    return 0;
}