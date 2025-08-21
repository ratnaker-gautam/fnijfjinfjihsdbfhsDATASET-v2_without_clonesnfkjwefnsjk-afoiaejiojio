//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

void displayStrengthBar(int strength);
int calculateStrength(const char *password);
int checkLength(const char *password);
int checkCharacterTypes(const char *password);
int checkCommonPatterns(const char *password);
void printPasswordDetails(const char *password, int strength);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove the newline character

    int strength = calculateStrength(password);
    printPasswordDetails(password, strength);

    return 0;
}

int calculateStrength(const char *password) {
    int lengthScore = checkLength(password);
    int characterScore = checkCharacterTypes(password);
    int patternScore = checkCommonPatterns(password);

    return lengthScore + characterScore + patternScore;
}

int checkLength(const char *password) {
    int length = strlen(password);
    if (length < 8) return 0;          // Weak
    if (length <= 12) return 1;        // Medium
    return 2;                           // Strong
}

int checkCharacterTypes(const char *password) {
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;

    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) hasUpper = 1;
        else if (islower(password[i])) hasLower = 1;
        else if (isdigit(password[i])) hasDigit = 1;
        else if (!isalnum(password[i])) hasSpecial = 1;
    }

    // Scoring based on character types used
    return (hasUpper + hasLower + hasDigit + hasSpecial - 1); // Max score 3 (if all 4 types used)
}

int checkCommonPatterns(const char *password) {
    // For simplicity, here we just assume a weak password if it contains "123", "abc", or "password"
    if (strstr(password, "123") || strstr(password, "abc") || strstr(password, "password")) {
        return 0; // Weak
    }
    return 1; // Medium / Strong otherwise
}

void printPasswordDetails(const char *password, int strength) {
    printf("\nPassword: %s\n", password);
    
    if (strength == 0) {
        printf("Strength: Weak\n");
        displayStrengthBar(0);
    } else if (strength == 1) {
        printf("Strength: Medium\n");
        displayStrengthBar(1);
    } else {
        printf("Strength: Strong\n");
        displayStrengthBar(2);
    }
}

void displayStrengthBar(int strength) {
    printf("Strength Visualization: ");
    switch(strength) {
        case 0:
            printf("[*]\n");
            break;
        case 1:
            printf("[**]\n");
            break;
        case 2:
            printf("[***]\n");
            break;
        default:
            printf("[*]\n");
            break;
    }
}