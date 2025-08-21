//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: light-weight
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MIN_PASSWORD_LENGTH 8

// Function declarations
int hasUppercase(const char* password);
int hasLowercase(const char* password);
int hasDigit(const char* password);
int hasSpecialChar(const char* password);
int isStrongPassword(const char* password);

int main() {
    char password[100];
    printf("Enter a password to check its strength: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove the newline character from fgets input
    size_t length = strlen(password);
    if (length > 0 && password[length - 1] == '\n') {
        password[length - 1] = '\0';
    }
    
    // Check password strength
    if (isStrongPassword(password)) {
        printf("Password strength: Strong\n");
    } else {
        printf("Password strength: Weak\n");
    }

    return 0;
}

// Function to check for uppercase letters
int hasUppercase(const char* password) {
    while (*password) {
        if (isupper((unsigned char)*password))
            return 1;
        password++;
    }
    return 0;
}

// Function to check for lowercase letters
int hasLowercase(const char* password) {
    while (*password) {
        if (islower((unsigned char)*password))
            return 1;
        password++;
    }
    return 0;
}

// Function to check for digits
int hasDigit(const char* password) {
    while (*password) {
        if (isdigit((unsigned char)*password))
            return 1;
        password++;
    }
    return 0;
}

// Function to check for special characters
int hasSpecialChar(const char* password) {
    const char specialChars[] = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    while (*password) {
        if (strchr(specialChars, (unsigned char)*password) != NULL)
            return 1;
        password++;
    }
    return 0;
}

// Function to determine if the password is strong
int isStrongPassword(const char* password) {
    int length = strlen(password);
    
    if (length < MIN_PASSWORD_LENGTH) {
        printf("Password must be at least %d characters long.\n", MIN_PASSWORD_LENGTH);
        return 0; // Weak password
    }

    if (!hasUppercase(password)) {
        printf("Password must contain at least one uppercase letter.\n");
        return 0; // Weak password
    }

    if (!hasLowercase(password)) {
        printf("Password must contain at least one lowercase letter.\n");
        return 0; // Weak password
    }

    if (!hasDigit(password)) {
        printf("Password must contain at least one digit.\n");
        return 0; // Weak password
    }

    if (!hasSpecialChar(password)) {
        printf("Password must contain at least one special character.\n");
        return 0; // Weak password
    }

    return 1; // Strong password
}