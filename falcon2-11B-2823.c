//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: sophisticated
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

// Function to check password strength
bool checkPasswordStrength(const char* password) {
    // Length of password should be at least 6 characters
    if (strlen(password) < 6) {
        printf("Password must be at least 6 characters long.\n");
        return false;
    }
    
    // Password should contain at least one uppercase letter, one lowercase letter, one digit, and one special character
    bool hasUppercase = false;
    bool hasLowercase = false;
    bool hasDigit = false;
    bool hasSpecialChar = false;
    
    for (int i = 0; i < strlen(password); i++) {
        char c = password[i];
        
        // Check for uppercase letter
        if (isupper(c)) {
            hasUppercase = true;
        }
        
        // Check for lowercase letter
        if (islower(c)) {
            hasLowercase = true;
        }
        
        // Check for digit
        if (isdigit(c)) {
            hasDigit = true;
        }
        
        // Check for special character
        if (!isalnum(c)) {
            hasSpecialChar = true;
        }
    }
    
    // If any of the conditions are not met, return false
    if (!hasUppercase ||!hasLowercase ||!hasDigit ||!hasSpecialChar) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one digit, and one special character.\n");
        return false;
    }
    
    // Otherwise, return true
    return true;
}

int main() {
    char password[100];
    
    // Get password from user
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from input
    password[strcspn(password, "\n")] = '\0';
    
    // Check password strength
    if (checkPasswordStrength(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }
    
    return 0;
}