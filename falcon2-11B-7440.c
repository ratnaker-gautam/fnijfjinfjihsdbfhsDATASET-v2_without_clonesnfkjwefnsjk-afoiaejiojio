//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check password strength
int checkPasswordStrength(char *password) {
    int length = strlen(password);
    int uppercaseCount = 0;
    int lowercaseCount = 0;
    int digitCount = 0;
    int specialCharCount = 0;
    
    // Check for uppercase characters
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercaseCount++;
        }
    }
    
    // Check for lowercase characters
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercaseCount++;
        }
    }
    
    // Check for digits
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            digitCount++;
        }
    }
    
    // Check for special characters
    for (int i = 0; i < length; i++) {
        if (isalnum(password[i])) {
            specialCharCount++;
        }
    }
    
    // Check for minimum length
    if (length < 8) {
        return 0;
    }
    
    // Calculate password strength
    int strength = (uppercaseCount + lowercaseCount + digitCount + specialCharCount) * 2;
    
    // Return strength score
    return strength;
}

// Main function
int main() {
    char password[100];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character
    password[strcspn(password, "\n")] = '\0';
    
    // Check password strength
    int strength = checkPasswordStrength(password);
    
    // Display strength score
    if (strength == 0) {
        printf("Password is too short.\n");
    }
    else if (strength < 25) {
        printf("Password strength: Weak\n");
    }
    else if (strength >= 25 && strength < 50) {
        printf("Password strength: Moderate\n");
    }
    else if (strength >= 50 && strength < 75) {
        printf("Password strength: Good\n");
    }
    else if (strength >= 75 && strength < 100) {
        printf("Password strength: Very Good\n");
    }
    else {
        printf("Password strength: Excellent\n");
    }
    
    return 0;
}