//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: ephemeral
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check password strength
int check_password_strength(const char *password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    
    // Define special characters
    const char *special_chars = "!@#$%^&*()-_=+[]{}|;:,.<>?";

    // Iterate through the password to check conditions
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) has_upper = 1;
        else if (islower(password[i])) has_lower = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else if (strchr(special_chars, password[i])) has_special = 1;
    }

    // Evaluate strength based on the presence of character types
    if (length < 8) return 0; // Too short
    if (!has_upper) return 1; // No uppercase letters
    if (!has_lower) return 2; // No lowercase letters
    if (!has_digit) return 3; // No digits
    if (!has_special) return 4; // No special characters

    return 5; // Strong password
}

// Function to generate a simple report of password checks
void generate_report(int strength) {
    switch (strength) {
        case 0:
            printf("Password is too short. It should be at least 8 characters long.\n");
            break;
        case 1:
            printf("Password lacks uppercase letters.\n");
            break;
        case 2:
            printf("Password lacks lowercase letters.\n");
            break;
        case 3:
            printf("Password lacks digits.\n");
            break;
        case 4:
            printf("Password lacks special characters.\n");
            break;
        case 5:
            printf("Password is strong!\n");
            break;
        default:
            printf("An unexpected error occurred.\n");
            break;
    }
}

// Main function
int main() {
    // Buffer for storing password input
    char password[100];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password: ");
    
    // Getting the password
    fgets(password, sizeof(password), stdin); // uses fgets to read the password
    password[strcspn(password, "\n")] = 0; // remove the newline character added by fgets

    // Check password strength
    int strength = check_password_strength(password);

    // Generate and display the report
    generate_report(strength);
    
    return 0; // Exit the program
}