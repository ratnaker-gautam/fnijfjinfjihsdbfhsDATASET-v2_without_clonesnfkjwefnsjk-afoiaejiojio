//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 128

void evaluate_password_strength(const char *password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    if (length < 8) {
        printf("Password is too short! It should be at least 8 characters long.\n");
        return;
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_upper = 1;
        } else if (islower(password[i])) {
            has_lower = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (!isalnum(password[i])) {
            has_special = 1;
        }
    }

    if (has_upper && has_lower && has_digit && has_special) {
        printf("Password strength: Strong\n");
    } else if ((has_upper || has_lower) && (has_digit || has_special) && length >= 10) {
        printf("Password strength: Medium\n");
    } else {
        printf("Password strength: Weak\n");
        if (!has_upper) {
            printf("- Consider adding uppercase letters.\n");
        }
        if (!has_lower) {
            printf("- Consider adding lowercase letters.\n");
        }
        if (!has_digit) {
            printf("- Consider adding digits.\n");
        }
        if (!has_special) {
            printf("- Consider adding special characters (e.g., @, #, $, %).\n");
        }
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Removing newline character if present
    password[strcspn(password, "\n")] = 0;

    evaluate_password_strength(password);

    return 0;
}