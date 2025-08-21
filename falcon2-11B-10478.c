//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check the strength of a password
int checkPasswordStrength(char* password) {
    // Check if the password is too short
    if (strlen(password) < 8) {
        printf("Your password must be at least 8 characters long.\n");
        return 0;
    }
    
    // Check if the password contains only alphanumeric characters
    int hasUpper = 0;
    int hasLower = 0;
    int hasNum = 0;
    int hasSymbol = 0;
    int hasUpperNum = 0;
    int hasLowerNum = 0;
    
    for (int i = 0; i < strlen(password); i++) {
        char c = password[i];
        if (isalpha(c)) {
            if (isupper(c)) {
                hasUpper = 1;
            } else if (islower(c)) {
                hasLower = 1;
            }
        } else if (isdigit(c)) {
            hasNum = 1;
        } else if (isalnum(c) || c == '_' || c == '-') {
            hasSymbol = 1;
        } else {
            return 0;
        }
    }
    
    // Check if the password contains at least one uppercase letter, one lowercase letter, one number, and one symbol
    if (hasUpper && hasLower && hasNum && hasSymbol) {
        printf("Your password is strong.\n");
        return 1;
    } else {
        printf("Your password is weak.\n");
        return 0;
    }
}

int main() {
    char password[100];
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    if (checkPasswordStrength(password)) {
        printf("Your password is strong.\n");
    } else {
        printf("Your password is weak.\n");
    }
    
    return 0;
}