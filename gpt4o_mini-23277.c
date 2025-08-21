//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check the strength of a password
int checkPasswordStrength(const char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    
    // Special characters
    const char *specialChars = "!@#$%^&*()-_=+[]{};:'\",.<>?/`~";
    
    // Check each character in the password
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpper = 1;
        } else if (islower(password[i])) {
            hasLower = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else if (strchr(specialChars, password[i]) != NULL) {
            hasSpecial = 1;
        }
    }

    // Calculate strength based on criteria
    int strength = 0;
    if (length >= 8) strength++;
    if (hasUpper) strength++;
    if (hasLower) strength++;
    if (hasDigit) strength++;
    if (hasSpecial) strength++;

    return strength;
}

// Function to interpret the strength score
void interpretStrength(int strength) {
    switch (strength) {
        case 0:
        case 1:
            printf("Password Strength: Very Weak\n");
            break;
        case 2:
            printf("Password Strength: Weak\n");
            break;
        case 3:
            printf("Password Strength: Medium\n");
            break;
        case 4:
            printf("Password Strength: Strong\n");
            break;
        default:
            printf("Invalid Strength Score\n");
            break;
    }
}

int main() {
    char password[100];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Enter a password to check its strength: ");
    fgets(password, sizeof(password), stdin);

    // Remove the newline character from fgets
    password[strcspn(password, "\n")] = '\0';

    int strengthScore = checkPasswordStrength(password);
    interpretStrength(strengthScore);

    if (strengthScore < 4) {
        printf("Tips to make your password stronger:\n");
        printf("1. Use at least 8 characters.\n");
        printf("2. Include both uppercase and lowercase characters.\n");
        printf("3. Use numbers and symbols.\n");
        printf("4. Avoid using common words and patterns.\n");
    } else {
        printf("Your password is strong! Remember to keep it safe.\n");
    }

    return 0;
}