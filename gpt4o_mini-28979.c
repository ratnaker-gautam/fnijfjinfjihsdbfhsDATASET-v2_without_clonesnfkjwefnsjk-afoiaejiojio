//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int evaluatePassword(const char* password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    const char* specialChars = "!@#$%^&*()-+";
    int score = 0;

    if (length < 8) {
        return 0; // Weak
    }
    if (length >= 8 && length < 12) {
        score += 1; // Fair
    } else {
        score += 2; // Good
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) hasUpper = 1;
        if (islower(password[i])) hasLower = 1;
        if (isdigit(password[i])) hasDigit = 1;
        if (strchr(specialChars, password[i]) != NULL) hasSpecial = 1;
    }

    if (hasUpper) score++;
    if (hasLower) score++;
    if (hasDigit) score++;
    if (hasSpecial) score++;

    return score;
}

void printPasswordStrength(int score) {
    switch (score) {
        case 0:
            printf("Password is too short. Minimum length is 8.\n");
            break;
        case 1:
            printf("Password strength: Weak. Try adding more variety.\n");
            break;
        case 2:
            printf("Password strength: Fair. Consider adding uppercase letters, digits, and special characters.\n");
            break;
        case 3:
            printf("Password strength: Good. Stronger than average, but could be improved.\n");
            break;
        case 4:
            printf("Password strength: Strong! Excellent choice for security.\n");
            break;
        default:
            printf("Unexpected score. Something went wrong!\n");
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove newline character from the input if present
    password[strcspn(password, "\n")] = 0;

    int score = evaluatePassword(password);
    printPasswordStrength(score);
    
    return 0;
}