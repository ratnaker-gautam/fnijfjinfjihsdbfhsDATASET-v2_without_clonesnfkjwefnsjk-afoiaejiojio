//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: curious
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function to check the strength of the password
const char* check_password_strength(const char* password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    if (length < 8) {
        return "Weak: Password too short! (minimum 8 characters required)";
    }

    for (int i = 0; i < length; i++) {
        if (isupper((unsigned char)password[i])) {
            has_upper = 1;
        } else if (islower((unsigned char)password[i])) {
            has_lower = 1;
        } else if (isdigit((unsigned char)password[i])) {
            has_digit = 1;
        } else if (ispunct((unsigned char)password[i])) {
            has_special = 1;
        }
    }

    if (!has_upper || !has_lower || !has_digit || !has_special) {
        return "Weak: Password must contain upper, lower, digit, and special characters.";
    }

    if (length >= 12 && has_upper && has_lower && has_digit && has_special) {
        return "Strong: Excellent password! Very secure.";
    }

    return "Moderate: Good try! But you can make it stronger.";
}

// Function to get user input securely
void get_password(char* password) {
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove newline character from the password
    password[strcspn(password, "\n")] = 0;
}

// Main function
int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Make sure your password contains at least:\n");
    printf("- 8 characters;\n");
    printf("- uppercase letters;\n");
    printf("- lowercase letters;\n");
    printf("- digits;\n");
    printf("- special characters.\n\n");

    get_password(password);
    
    const char* strength_message = check_password_strength(password);
    printf("Password: '%s'\n", password);
    printf("Strength Check: %s\n", strength_message);

    return 0;
}