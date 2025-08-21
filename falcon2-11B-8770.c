//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: expert-level
#include <stdio.h>
#include <string.h>

// Function to check password strength
int checkPasswordStrength(char* password) {
    // Minimum length of password
    int minLength = 8;
    
    // Minimum number of uppercase letters
    int minUppercase = 1;
    
    // Minimum number of lowercase letters
    int minLowercase = 1;
    
    // Minimum number of digits
    int minDigits = 1;
    
    // Minimum number of special characters
    int minSpecialChar = 1;
    
    // Check password length
    if (strlen(password) < minLength) {
        printf("Password is too short!\n");
        return 0;
    }
    
    // Check uppercase letters
    int uppercaseCount = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') {
            uppercaseCount++;
        }
    }
    if (uppercaseCount < minUppercase) {
        printf("Password should have at least %d uppercase letter(s).\n", minUppercase - uppercaseCount);
        return 0;
    }
    
    // Check lowercase letters
    int lowercaseCount = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= 'a' && password[i] <= 'z') {
            lowercaseCount++;
        }
    }
    if (lowercaseCount < minLowercase) {
        printf("Password should have at least %d lowercase letter(s).\n", minLowercase - lowercaseCount);
        return 0;
    }
    
    // Check digits
    int digitCount = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= '0' && password[i] <= '9') {
            digitCount++;
        }
    }
    if (digitCount < minDigits) {
        printf("Password should have at least %d digit(s).\n", minDigits - digitCount);
        return 0;
    }
    
    // Check special characters
    int specialCharCount = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (strchr("!@#$%^&*()_+-=[]{}|;:'\",.<>/?~", password[i])!= NULL) {
            specialCharCount++;
        }
    }
    if (specialCharCount < minSpecialChar) {
        printf("Password should have at least %d special character(s).\n", minSpecialChar - specialCharCount);
        return 0;
    }
    
    // Password is strong
    printf("Password is strong!\n");
    return 1;
}

int main() {
    char password[100];
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    if (checkPasswordStrength(password)) {
        printf("Password is strong!\n");
    } else {
        printf("Password is weak!\n");
    }
    return 0;
}