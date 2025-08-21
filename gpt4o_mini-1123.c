//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: retro
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
void display_intro();
int check_password_strength(const char *password);
void display_strength(int strength_code);

int main() {
    char password[MAX_PASSWORD_LENGTH];
    
    // Display program introduction
    display_intro();
    
    // Prompt for password input
    printf("Enter your password (up to %d characters): ", MAX_PASSWORD_LENGTH - 1);
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove the newline character if present
    password[strcspn(password, "\n")] = 0;

    // Check the password strength
    int strength_code = check_password_strength(password);
    
    // Display the strength of the password
    display_strength(strength_code);
    
    return 0;
}

// Function to display the program introduction
void display_intro() {
    printf("=========================================\n");
    printf("        PASSWORD STRENGTH CHECKER       \n");
    printf("=========================================\n");
    printf("Welcome, brave user! Let's check if your password is secure!\n");
    printf("Please ensure it meets our strength criteria.\n");
    printf("=========================================\n");
}

// Function to check the strength of a password
int check_password_strength(const char *password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    if (length < 8) return 0; // Too short

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) has_upper = 1;
        else if (islower(password[i])) has_lower = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else if (ispunct(password[i])) has_special = 1;
    }

    if (has_upper && has_lower && has_digit && has_special) return 4;  // Very Strong
    if ((has_upper && has_lower && has_digit) || (has_upper && has_lower && has_special) 
        || (has_upper && has_digit && has_special) || (has_lower && has_digit && has_special)) 
        return 3; // Strong
    if (has_upper || has_lower || has_digit) return 2; // Weak

    return 1; // Very Weak
}

// Function to display the strength level of the password
void display_strength(int strength_code) {
    switch (strength_code) {
        case 4:
            printf("Your password is: VERY STRONG! 💪\n");
            printf("Great job! Your password has everything needed for robust security.\n");
            break;
        case 3:
            printf("Your password is: STRONG! 🛡️\n");
            printf("Good work! It's solid, but there's room for improvement.\n");
            break;
        case 2:
            printf("Your password is: WEAK! ⚠️\n");
            printf("This password is not very secure. Try adding more complexity!\n");
            break;
        case 1:
            printf("Your password is: VERY WEAK! 🔒\n");
            printf("This password is far too easy to guess. Please strengthen it!\n");
            break;
        default:
            printf("Error in password evaluation.\n");
            break;
    }
}