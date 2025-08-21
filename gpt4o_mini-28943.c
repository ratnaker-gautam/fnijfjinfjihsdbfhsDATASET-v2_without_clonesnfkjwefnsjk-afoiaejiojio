//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

int hasUpperCase(const char *password) {
    while (*password) {
        if (isupper(*password)) return 1;
        password++;
    }
    return 0;
}

int hasLowerCase(const char *password) {
    while (*password) {
        if (islower(*password)) return 1;
        password++;
    }
    return 0;
}

int hasDigit(const char *password) {
    while (*password) {
        if (isdigit(*password)) return 1;
        password++;
    }
    return 0;
}

int hasSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/";
    while (*password) {
        if (strchr(specialChars, *password)) return 1;
        password++;
    }
    return 0;
}

int isValidLength(const char *password) {
    int length = strlen(password);
    return length >= MIN_LENGTH && length <= MAX_LENGTH;
}

void passwordStrengthChecker(const char *password) {
    if (!isValidLength(password)) {
        printf("Password must be between %d and %d characters.\n", MIN_LENGTH, MAX_LENGTH);
        return;
    }
    
    int upper = hasUpperCase(password);
    int lower = hasLowerCase(password);
    int digit = hasDigit(password);
    int special = hasSpecialChar(password);
    
    int strengthScore = upper + lower + digit + special;
    
    printf("Password Strength Analysis:\n");
    printf(" - Contains upper-case letters: %s\n", upper ? "Yes" : "No");
    printf(" - Contains lower-case letters: %s\n", lower ? "Yes" : "No");
    printf(" - Contains digits: %s\n", digit ? "Yes" : "No");
    printf(" - Contains special characters: %s\n", special ? "Yes" : "No");
    
    switch (strengthScore) {
        case 0:
            printf("Password strength: Very Weak\n");
            break;
        case 1:
            printf("Password strength: Weak\n");
            break;
        case 2:
            printf("Password strength: Moderate\n");
            break;
        case 3:
            printf("Password strength: Strong\n");
            break;
        case 4:
            printf("Password strength: Very Strong\n");
            break;
        default:
            break;
    }
}

int main() {
    char password[256];
    
    printf("Enter your password (max 255 characters): ");
    fgets(password, sizeof(password), stdin);
    
    // Remove trailing newline character
    password[strcspn(password, "\n")] = 0;
    
    passwordStrengthChecker(password);
    
    return 0;
}