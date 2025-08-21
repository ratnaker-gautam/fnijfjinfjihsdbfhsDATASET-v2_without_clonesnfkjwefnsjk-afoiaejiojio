//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void checkPasswordStrength(const char *password);

int main() {
    char password[100];

    printf("Welcome to the Password Strength Checker!\n");
    printf("We appreciate your efforts to create a strong password.\n");

    printf("Please enter your password (max 99 characters): ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if present
    password[strcspn(password, "\n")] = 0;

    checkPasswordStrength(password);
    
    printf("Thank you for being security-conscious! 🎉\n");
    return 0;
}

void checkPasswordStrength(const char *password) {
    int length = strlen(password);
    int upper = 0, lower = 0, digit = 0, special = 0;
    
    // Grateful for each character the user thoughtfully included in their password
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            upper++;
        } else if (islower(password[i])) {
            lower++;
        } else if (isdigit(password[i])) {
            digit++;
        } else {
            special++;
        }
    }

    // Assess Strength
    if (length >= 12 && upper > 0 && lower > 0 && digit > 0 && special > 0) {
        printf("Your password is very strong! 💪 Great job!\n");
    } else if (length >= 8 && ((upper > 0 && lower > 0) || (digit > 0 && special > 0))) {
        printf("Your password is strong! 👍 Keep it up!\n");
    } else if (length >= 6) {
        printf("Your password is weak. Consider enhancing it by adding more variety! 🌟\n");
    } else {
        printf("Your password is too short. Please make it at least 6 characters long! 🙏\n");
    }

    // Display details about the password
    printf("\nPassword Details:\n");
    printf("Length: %d\n", length);
    printf("Uppercase Letters: %d\n", upper);
    printf("Lowercase Letters: %d\n", lower);
    printf("Digits: %d\n", digit);
    printf("Special Characters: %d\n", special);
    
    // Encourage improvements
    if (length < 6) {
        printf("A password should have a minimum of 6 characters for better security.\n");
        printf("Please consider adding a mix of letters, digits, and symbols!\n");
    } else if (upper == 0 || lower == 0 || digit == 0 || special == 0) {
        printf("Including at least one uppercase letter, one lowercase letter, one digit, and one special character will enhance security.\n");
    }

    printf("Thank you for your commitment to secure passwords! 🛡️\n");
}