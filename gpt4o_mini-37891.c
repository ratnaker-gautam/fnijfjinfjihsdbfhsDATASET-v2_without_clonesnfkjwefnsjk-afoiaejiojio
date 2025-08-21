//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8

// Function prototypes
int checkPasswordStrength(const char *password);
void displayStrength(int strength);

int main() {
    char password[128];
    
    // A warm greeting for the user!
    printf("Welcome to the Password Strength Checker! Your security matters!\n");
    printf("Please enter a password to check its strength: ");
    
    // Reading password input from user
    if (fgets(password, sizeof(password), stdin) == NULL) {
        printf("An error occurred while reading the password.\n");
        return 1;
    }

    // Remove the newline character if it’s present
    password[strcspn(password, "\n")] = 0;

    // Check the strength of the entered password
    int strength = checkPasswordStrength(password);
    displayStrength(strength);
    
    return 0;
}

// Function to evaluate the strength of the password
int checkPasswordStrength(const char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    
    if (length < MIN_LENGTH) {
        printf("Password length is insufficient, please make it at least %d characters.\n", MIN_LENGTH);
        return 0; // weak
    }

    // Checking for various character types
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

    // Gratefully counting the various character types
    int strength = hasUpper + hasLower + hasDigit + hasSpecial;

    return strength; // strength is a sum of the strengths
}

// Function to display the strength of the password
void displayStrength(int strength) {
    // Thankful tone in the output messages!
    switch (strength) {
        case 0:
        case 1:
            printf("Your password is very weak. Please consider making it stronger.\n");
            break;
        case 2:
            printf("Your password is weak. A little more complexity would be wonderful!\n");
            break;
        case 3:
            printf("Your password is moderately strong. Great job! A few more tweaks can make it even better.\n");
            break;
        case 4:
            printf("Congratulations! Your password is strong! You truly value your security.\n");
            break;
        default:
            printf("Hmm, something went wrong. Please feel free to try again.\n");
            break;
    }
}