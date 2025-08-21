//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: random
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function declarations
void getInput(char *password);
int isStrongPassword(char *password);
void classifyStrength(int score);

int main() {
    char password[MAX_LENGTH];
    
    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (max %d characters):\n", MAX_LENGTH - 1);
    
    getInput(password);
    
    int strengthScore = isStrongPassword(password);
    classifyStrength(strengthScore);
    
    return 0;
}

// Function to get user input for password
void getInput(char *password) {
    fgets(password, MAX_LENGTH, stdin);
    password[strcspn(password, "\n")] = 0; // Remove trailing newline
}

// Function to evaluate password strength
int isStrongPassword(char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    
    if (length < 8) {
        printf("Password must be at least 8 characters long.\n");
        return 0;
    }
    
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpper = 1;
        } else if (islower(password[i])) {
            hasLower = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else {
            hasSpecial = 1; 
        }
    }
    
    int score = hasUpper + hasLower + hasDigit + hasSpecial;
    return score;
}

// Function to classify password strength based on score
void classifyStrength(int score) {
    switch (score) {
        case 0:
            printf("Your password is very weak.\n");
            break;
        case 1:
            printf("Your password is weak.\n");
            break;
        case 2:
            printf("Your password is moderate.\n");
            break;
        case 3:
            printf("Your password is strong.\n");
            break;
        case 4:
            printf("Your password is very strong!\n");
            break;
        default:
            printf("Unexpected error.\n");
            break;
    }
}

// Bonus function: Suggest a stronger password
void suggestStrongerPassword() {
    printf("Consider using a mix of uppercase, lowercase, digits, and special characters.\n");
    printf("Example: %s\n", "N3wP@ssw0rd!");
}