//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8

// Function to check password strength
int check_password_strength(const char *password) {
    int length = strlen(password);
    if (length < MIN_LENGTH) {
        return 0; // Password too short
    }

    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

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

    // Check if all character types are present
    if (has_upper && has_lower && has_digit && has_special) {
        return 4; // Strong password
    } else if ((has_upper + has_lower + has_digit + has_special) >= 3) {
        return 3; // Moderate password
    } else if ((has_upper + has_lower + has_digit + has_special) >= 2) {
        return 2; // Weak password
    } else {
        return 1; // Very weak password
    }
}

// Function to print password strength
void print_password_strength(int strength) {
    switch (strength) {
        case 4:
            printf("Password strength: Strong\n");
            break;
        case 3:
            printf("Password strength: Moderate\n");
            break;
        case 2:
            printf("Password strength: Weak\n");
            break;
        case 1:
            printf("Password strength: Very Weak\n");
            break;
        default:
            printf("Password is too short.\n");
            break;
    }
}

int main() {
    char password[100];

    printf("Enter a password to check its strength: ");
    fgets(password, sizeof(password), stdin);

    // Remove newline character if present
    password[strcspn(password, "\n")] = 0;

    int strength = check_password_strength(password);
    print_password_strength(strength);

    return 0;
}