//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20
#define LOWERCASE 1
#define UPPERCASE 2
#define DIGIT 3
#define SPECIAL 4

void print_strength_message(int strength) {
    switch (strength) {
        case 0:
            printf("Your password is very weak.\n");
            break;
        case 1:
            printf("Your password is weak.\n");
            break;
        case 2:
            printf("Your password is moderate.\n");
            break;
        case 3:
            printf("Your password is strong.\n");
            break;
        case 4:
            printf("Your password is very strong.\n");
            break;
        default:
            printf("Unexpected strength level.\n");
    }
}

int assess_strength(const char *password) {
    int length = strlen(password);
    int has_lower = 0, has_upper = 0, has_digit = 0, has_special = 0;
    
    // Check for password length constraint
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return 0; // Very weak
    }

    // Check presence of character types
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            has_lower = 1;
        } else if (isupper(password[i])) {
            has_upper = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (ispunct(password[i])) {
            has_special = 1;
        }
    }

    int strength = has_lower + has_upper + has_digit + has_special;

    if (strength == 0) {
        return 0; // Very weak
    } else if (strength == 1) {
        return 1; // Weak
    } else if (strength == 2) {
        return 2; // Moderate
    } else if (strength == 3) {
        return 3; // Strong
    } else {
        return 4; // Very strong
    }
}

int main() {
    char password[256];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (between %d and %d characters): ", MIN_LENGTH, MAX_LENGTH);
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline character

    int strength = assess_strength(password);
    print_strength_message(strength);

    return 0;
}