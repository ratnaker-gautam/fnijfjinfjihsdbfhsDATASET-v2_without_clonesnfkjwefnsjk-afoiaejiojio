//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function declarations
void checkPasswordStrength(char *password);
int isUpperCase(char c);
int isLowerCase(char c);
int isDigit(char c);
int isSpecialCharacter(char c);

// Main function
int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("===================================================================\n");
    printf("🎉🎉 Welcome to the Ultimate Password Strength Checker! 🎉🎉\n");
    printf("===================================================================\n");
    printf("Please enter your password (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password[strcspn(password, "\n")] = 0; // Remove trailing newline character

    checkPasswordStrength(password);

    printf("===================================================================\n");
    printf("Thank you for using the Password Strength Checker! Stay safe! 🌟\n");
    printf("===================================================================\n");

    return 0;
}

// Function to check the strength of the password
void checkPasswordStrength(char *password) {
    int length = strlen(password);
    int upper = 0, lower = 0, digit = 0, special = 0;
    
    if (length < 8) {
        printf("Your password is too short! (minimum 8 characters required)\n");
    } else {
        for (int i = 0; i < length; i++) {
            if (isUpperCase(password[i])) upper++;
            else if (isLowerCase(password[i])) lower++;
            else if (isDigit(password[i])) digit++;
            else if (isSpecialCharacter(password[i])) special++;
        }

        printf("✨ Password Strength Analysis: ✨\n");
        printf("Length: %d characters\n", length);
        printf("Uppercase letters: %d\n", upper);
        printf("Lowercase letters: %d\n", lower);
        printf("Digits: %d\n", digit);
        printf("Special characters: %d\n", special);

        // Determine strength
        if (length >= 12 && upper > 1 && lower > 1 && digit > 1 && special > 2) {
            printf("🚀 Your password is STRONG! 🚀\n");
        } else if (length >= 10 && (upper > 0 && lower > 0) && (digit > 0 || special > 0)) {
            printf("👍 Your password is MEDIUM! 👍\n");
        } else {
            printf("⚠️ Your password is WEAK! ⚠️\n");
        }
    }
}

// Function to check if character is uppercase
int isUpperCase(char c) {
    return c >= 'A' && c <= 'Z';
}

// Function to check if character is lowercase
int isLowerCase(char c) {
    return c >= 'a' && c <= 'z';
}

// Function to check if character is a digit
int isDigit(char c) {
    return c >= '0' && c <= '9';
}

// Function to check if character is a special character
int isSpecialCharacter(char c) {
    const char *specialChars = "!@#$%^&*()-_=+[]{};:'\",.<>?/";
    return strchr(specialChars, c) != NULL;
}