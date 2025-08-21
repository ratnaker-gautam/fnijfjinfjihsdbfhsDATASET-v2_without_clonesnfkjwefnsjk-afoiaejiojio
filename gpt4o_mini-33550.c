//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8

// Function to check password strength
int check_password_strength(const char *password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    // Special characters set
    const char *special_chars = "!@#$%^&*()-_=+[{]}\\|;:'\",<.>/?";

    if (length < MIN_LENGTH) {
        return 0; // Password too short
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_upper = 1;
        } else if (islower(password[i])) {
            has_lower = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (strchr(special_chars, password[i])) {
            has_special = 1;
        }
    }

    // Validate strength
    if (has_upper && has_lower && has_digit && has_special) {
        return 4; // Very Strong
    } else if ((has_upper && has_lower && has_digit) || 
               (has_upper && has_lower && has_special) || 
               (has_digit && has_lower && has_special) || 
               (has_upper && has_digit && has_special)) {
        return 3; // Strong
    } else if ( (has_upper && has_lower) || 
                (has_upper && has_digit) || 
                (has_lower && has_digit) || 
                (has_upper && has_special) || 
                (has_lower && has_special) || 
                (has_digit && has_special) ) {
        return 2; // Moderate
    } else {
        return 1; // Weak
    }
}

// Function to provide feedback based on password strength
void print_strength_feedback(int strength) {
    switch (strength) {
        case 4:
            printf("Your password is Very Strong!\n");
            break;
        case 3:
            printf("Your password is Strong.\n");
            break;
        case 2:
            printf("Your password is Moderate.\n");
            break;
        case 1:
            printf("Your password is Weak. Consider using\n");
            printf("more characters, a mix of upper and lower case,\n");
            printf("digits, and special symbols.\n");
            break;
        default:
            printf("Error in calculating password strength.\n");
            break;
    }
}

// Main function to execute the password strength checker
int main() {
    char password[100];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password: ");
    fgets(password, sizeof(password), stdin);

    // Remove trailing newline from password
    password[strcspn(password, "\n")] = '\0';

    int strength = check_password_strength(password);
    print_strength_feedback(strength);

    return 0;
}