//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8

// Function to check password strength
const char *checkPasswordStrength(const char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;

    if (length < MIN_LENGTH) {
        return "Weak: Password must be at least 8 characters long.";
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) hasUpper = 1;
        else if (islower(password[i])) hasLower = 1;
        else if (isdigit(password[i])) hasDigit = 1;
        else if (ispunct(password[i])) hasSpecial = 1;
    }

    int criteriaMet = hasUpper + hasLower + hasDigit + hasSpecial;

    switch (criteriaMet) {
        case 4:
            return "Strong: Meets all criteria.";
        case 3:
            return "Moderate: Missing one criterion.";
        case 2:
            return "Weak: Missing two criteria.";
        case 1:
            return "Very Weak: Only one criterion met.";
        default:
            return "Very Weak: No criteria met.";
    }
}

// Function to provide statistics
void provideStatistics(const char *password) {
    int length = strlen(password);
    int uppercase = 0, lowercase = 0, digits = 0, special = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) uppercase++;
        else if (islower(password[i])) lowercase++;
        else if (isdigit(password[i])) digits++;
        else if (ispunct(password[i])) special++;
    }

    printf("\nPassword Statistics:\n");
    printf("Length: %d\n", length);
    printf("Uppercase Letters: %d\n", uppercase);
    printf("Lowercase Letters: %d\n", lowercase);
    printf("Digits: %d\n", digits);
    printf("Special Characters: %d\n", special);
}

int main() {
    char password[256];

    printf("Enter a password (max 255 characters): ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from string if present
    password[strcspn(password, "\n")] = '\0';

    const char *strength = checkPasswordStrength(password);
    printf("\nPassword Strength: %s\n", strength);
    
    // Provide statistics about the password
    provideStatistics(password);
    
    return 0;
}