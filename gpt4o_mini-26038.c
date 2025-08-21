//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
int isStrongPassword(char *password);
void printStrengthMessage(int strength);
void getPassword(char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter a password (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    
    // Get password input from user
    getPassword(password);
    
    // Check the strength of the password
    int strength = isStrongPassword(password);
    
    // Print the strength message based on the evaluation
    printStrengthMessage(strength);
    
    return 0;
}

// Function to check the strength of the password
int isStrongPassword(char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    
    // If the password is less than 8 characters, it's weak
    if (length < 8) {
        return 0;
    }
    
    // Check each character
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpper = 1; // Found at least one uppercase letter
        } else if (islower(password[i])) {
            hasLower = 1; // Found at least one lowercase letter
        } else if (isdigit(password[i])) {
            hasDigit = 1; // Found at least one digit
        } else if (ispunct(password[i])) {
            hasSpecial = 1; // Found at least one special character
        }
    }

    // Calculate strength based on criteria met
    return hasUpper + hasLower + hasDigit + hasSpecial;
}

// Function to print the strength message
void printStrengthMessage(int strength) {
    switch (strength) {
        case 0:
            printf("Your password is very weak. Consider using at least 8 characters.\n");
            break;
        case 1:
            printf("Your password is weak. Try including uppercase letters, digits, or special characters.\n");
            break;
        case 2:
            printf("Your password is fair. It has some variety but can be improved.\n");
            break;
        case 3:
            printf("Your password is strong. Good job!\n");
            break;
        case 4:
            printf("Your password is very strong! Excellent choice of characters!\n");
            break;
        default:
            printf("Unexpected strength value.\n");
            break;
    }
}

// Function to safely get password input from user
void getPassword(char *password) {
    // Using fgets to get input while preventing buffer overflow
    if (fgets(password, MAX_PASSWORD_LENGTH, stdin) != NULL) {
        // Remove trailing newline character, if present
        password[strcspn(password, "\n")] = '\0';
    }
}