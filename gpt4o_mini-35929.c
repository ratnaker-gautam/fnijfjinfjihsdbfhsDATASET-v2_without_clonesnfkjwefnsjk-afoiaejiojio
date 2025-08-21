//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

void print_strength_message(int strength) {
    switch (strength) {
        case 0:
            printf("Weak: Password does not meet any criteria.\n");
            break;
        case 1:
            printf("Weak: Password must be longer and include other character types.\n");
            break;
        case 2:
            printf("Moderate: Password length is good, but could use a mix of characters.\n");
            break;
        case 3:
            printf("Strong: Password is well-formed and secure.\n");
            break;
        default:
            printf("Error: Invalid strength value.\n");
            break;
    }
}

int evaluate_password_strength(const char *password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    if (length < 8)
        return 0; // Weak

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_upper = 1;
        } else if (islower(password[i])) {
            has_lower = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (ispunct(password[i])) {
            has_special = 1;
        }
    }

    if (has_upper && has_lower && has_digit && has_special) {
        return 3; // Strong
    } else if ((has_upper || has_lower) && (has_digit || has_special)) {
        return 2; // Moderate
    }

    return 1; // Weak
}

void check_password() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password (up to %d characters): ", MAX_PASSWORD_LENGTH - 1);
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Remove newline character from fgets
    password[strcspn(password, "\n")] = '\0';

    int strength = evaluate_password_strength(password);
    print_strength_message(strength);
}

int main() {
    printf("Welcome to the Password Strength Checker!\n");
    printf("Please input your password to check its strength.\n");
    check_password();

    return 0;
}