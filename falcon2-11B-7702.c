//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: asynchronous
#include <stdio.h>
#include <string.h>

// Function to check password strength
int checkPasswordStrength(char* password) {
    // Check minimum length of password
    if (strlen(password) < 6) {
        return 0;
    }
    
    // Check if password contains any digit
    int hasDigit = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            hasDigit = 1;
            break;
        }
    }
    if (!hasDigit) {
        return 0;
    }
    
    // Check if password contains any uppercase letter
    int hasUppercase = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            hasUppercase = 1;
            break;
        }
    }
    if (!hasUppercase) {
        return 0;
    }
    
    // Check if password contains any lowercase letter
    int hasLowercase = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            hasLowercase = 1;
            break;
        }
    }
    if (!hasLowercase) {
        return 0;
    }
    
    // Check if password contains any special character
    int hasSpecialChar = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (!isalnum(password[i])) {
            hasSpecialChar = 1;
            break;
        }
    }
    if (!hasSpecialChar) {
        return 0;
    }
    
    // Password is strong
    return 1;
}

int main() {
    // Prompt user to enter password
    char password[100];
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from input
    password[strcspn(password, "\n")] = '\0';
    
    // Check password strength
    int strength = checkPasswordStrength(password);
    
    // Output password strength
    if (strength == 0) {
        printf("Password is weak.\n");
    } else {
        printf("Password is strong.\n");
    }
    
    return 0;
}