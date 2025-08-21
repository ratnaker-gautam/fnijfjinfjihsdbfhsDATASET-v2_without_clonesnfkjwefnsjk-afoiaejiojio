//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check password strength
int checkPasswordStrength(const char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;

    // Define special characters list
    const char *specialChars = "!@#$%^&*()-_=+[]{}|;:',<.>/?";
    
    // Analyze the password
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpper = 1;
        } else if (islower(password[i])) {
            hasLower = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else if (strchr(specialChars, password[i])) {
            hasSpecial = 1;
        }
    }

    // Determine overall strength
    if (length < 8) {
        return 0; // Too short, weak
    }
    if (hasUpper + hasLower + hasDigit + hasSpecial < 3) {
        return 1; // Moderate strength
    }
    return 2; // Strong password
}

// Function to display strength message
void displayStrengthMessage(int strength) {
    switch (strength) {
        case 0:
            printf("Your password is too weak. Please choose a password with at least 8 characters and include a mix of upper case letters, lower case letters, digits, and special characters.\n");
            break;
        case 1:
            printf("Your password has moderate strength. Consider adding more variety with upper case letters and special characters to enhance its strength.\n");
            break;
        case 2:
            printf("Congratulations! Your password is strong. You've included a healthy mix of characters.\n");
            break;
        default:
            printf("An unexpected error occurred; please try again.\n");
            break;
    }
}

// Main function to drive the program
int main() {
    char password[100];

    printf("Welcome to the Password Strength Checker.\n");
    printf("Please enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from input
    password[strcspn(password, "\n")] = 0;

    // Check password strength
    int strength = checkPasswordStrength(password);
    
    // Display the result
    displayStrengthMessage(strength);

    return 0;
}