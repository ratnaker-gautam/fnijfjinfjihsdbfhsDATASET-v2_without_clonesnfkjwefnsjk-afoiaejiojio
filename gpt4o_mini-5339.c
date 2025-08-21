//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: portable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function to check password strength
const char* checkPasswordStrength(const char* password) {
    int length = strlen(password);
    if (length < 8) {
        return "Weak: Password too short, must be at least 8 characters.";
    }

    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    const char specialCharacters[] = "!@#$%^&*()-_+=<>?,.";

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) hasUpper = 1;
        else if (islower(password[i])) hasLower = 1;
        else if (isdigit(password[i])) hasDigit = 1;
        else if (strchr(specialCharacters, password[i])) hasSpecial = 1;
    }

    if (!hasUpper || !hasLower || !hasDigit || !hasSpecial) {
        return "Weak: Password must contain upper, lower, digit, and special.";
    }

    int repeatCount = 0;
    for (int i = 0; i < length - 1; i++) {
        if (password[i] == password[i + 1]) {
            repeatCount++;
        }
    }

    if (repeatCount > 1) {
        return "Weak: Password has too many consecutive identical characters.";
    }
    
    return "Strong: Password meets all strength criteria.";
}

// Function to read password input from user
void readPassword(char* password) {
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove newline character from input
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    readPassword(password);
    
    const char* strength = checkPasswordStrength(password);
    printf("%s\n", strength);

    return 0;
}