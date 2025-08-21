//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
void checkPasswordStrength(char *password);
int isStrongPassword(char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("🎉 Welcome to the Super Fun Password Strength Checker! 🎉\n");
    printf("Please enter your password (max %d characters): \n", MAX_PASSWORD_LENGTH - 1);
    
    // Read the password from user input
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove newline character if it exists
    password[strcspn(password, "\n")] = 0;

    // Check the password strength
    checkPasswordStrength(password);
    
    return 0;
}

void checkPasswordStrength(char *password) {
    int strength = isStrongPassword(password);

    printf("\n🔍 Analyzing your password...\n");

    if (strength == 0) {
        printf("Oh no! Your password is too weak! 😔\n");
        printf("Make sure it has at least 8 characters, including upper and lower case letters,\n");
        printf("numbers, and special characters. Give it another shot! 💪\n");
    } else if (strength == 1) {
        printf("Your password is decent! 😊\n");
        printf("But there's room for improvement. Consider adding some unique characters! 🌟\n");
    } else {
        printf("🎉 Wow! Your password is strong! 🎊\n");
        printf("It satisfies all the requirements. Great job! 👍 Keep it safe and sound! 🔒\n");
    }
}

int isStrongPassword(char *password) {
    int length = strlen(password);
    
    if (length < 8) {
        return 0; // Too short
    }
    
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpper = 1;
        } else if (islower(password[i])) {
            hasLower = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else if (ispunct(password[i])) {
            hasSpecial = 1;
        }
    }

    // Check for all conditions
    if (hasUpper && hasLower && hasDigit && hasSpecial) {
        return 2; // Strong
    } else if ((hasUpper + hasLower + hasDigit + hasSpecial) >= 3) {
        return 1; // Decent
    }
    
    return 0; // Weak
}