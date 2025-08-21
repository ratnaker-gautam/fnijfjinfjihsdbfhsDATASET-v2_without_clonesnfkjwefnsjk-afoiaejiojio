//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8

// Function to check the password strength
int check_password_strength(const char *password) {
    int length = strlen(password);
    if (length < MIN_LENGTH) {
        return 0; // Too short
    }

    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) has_upper = 1;
        else if (islower(password[i])) has_lower = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else if (ispunct(password[i])) has_special = 1;
    }

    return has_upper + has_lower + has_digit + has_special;
}

// Function to provide password strength feedback
void print_strength_feedback(const char *password) {
    int strength = check_password_strength(password);

    if (strength == 0) {
        printf("Password is too short. Must be at least %d characters.\n", MIN_LENGTH);
    } else if (strength == 1) {
        printf("Weak password. Try adding uppercase letters, numbers, or special characters.\n");
    } else if (strength == 2) {
        printf("Moderate password. Consider mixing it up with more variety.\n");
    } else if (strength == 3) {
        printf("Strong password! Great job!\n");
    } else {
        printf("Very strong password! You've nailed it!\n");
    }
}

int main() {
    char password[100]; // Buffer to hold the password

    // Prompt user for password
    printf("Enter your password for strength check: ");
    if (fgets(password, sizeof(password), stdin) != NULL) {
        // Remove newline character if present
        password[strcspn(password, "\n")] = 0;

        // Print feedback on the password
        print_strength_feedback(password);
    } else {
        printf("Input error. Please try again.\n");
    }

    return 0;
}