//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function to check the strength of the password.
int check_password_strength(const char *password) {
    int length = strlen(password);
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        printf("Error: Password must be between %d and %d characters.\n", MIN_LENGTH, MAX_LENGTH);
        return 0;
    }

    int has_lower = 0, has_upper = 0, has_digit = 0, has_special = 0;
    const char *special_characters = "!@#$%^&*()-_=+[]{};:'\",.<>?/`~";

    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            has_lower = 1;
        }
        if (isupper(password[i])) {
            has_upper = 1;
        }
        if (isdigit(password[i])) {
            has_digit = 1;
        }
        if (strchr(special_characters, password[i]) != NULL) {
            has_special = 1;
        }
    }

    int strength_score = has_lower + has_upper + has_digit + has_special;
    
    return strength_score;
}

void evaluate_strength(int strength_score) {
    if (strength_score < 2) {
        printf("Weak Password: Consider using uppercase letters, numbers, and special characters.\n");
    } else if (strength_score == 2) {
        printf("Moderate Password: A mix of character types is required for improved strength.\n");
    } else if (strength_score == 3) {
        printf("Strong Password: Keep up the good work!\n");
    } else {
        printf("Very Strong Password: Excellent choice, your password is very secure!\n");
    }
}

int main() {
    char password[MAX_LENGTH + 1];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (8 to 20 characters): ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from fgets
    password[strcspn(password, "\n")] = 0;

    int strength_score = check_password_strength(password);

    if (strength_score) {
        printf("Your password meets the length requirement.\n");
        evaluate_strength(strength_score);
    } else {
        printf("Password did not meet the strength requirements. Please try again.\n");
    }

    return 0;
}