//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
int check_length(char* password);
int check_uppercase(char* password);
int check_lowercase(char* password);
int check_digit(char* password);
int check_special_characters(char* password);
void assess_password_strength(char* password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    // The grand introduction to our Password Strength Checker
    printf("=========================================\n");
    printf("        Password Strength Checker\n");
    printf("=========================================\n");

    // Prompt user for their cherished password
    printf("Enter your password (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove the trailing newline character from fgets
    password[strcspn(password, "\n")] = 0;

    // Time to assess the strength of the password
    assess_password_strength(password);

    return 0;
}

// Function to check the length of the password
int check_length(char* password) {
    return strlen(password) >= 8; // Minimum length of 8
}

// Function to check for uppercase letters
int check_uppercase(char* password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check for lowercase letters
int check_lowercase(char* password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (islower(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check for digits
int check_digit(char* password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check for special characters
int check_special_characters(char* password) {
    char special_characters[] = "!@#$%^&*()_+-=[]{}|;':\",.<>?/";
    for (int i = 0; password[i] != '\0'; i++) {
        if (strchr(special_characters, password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to categorize and display password strength
void assess_password_strength(char* password) {
    int length_flag = check_length(password);
    int uppercase_flag = check_uppercase(password);
    int lowercase_flag = check_lowercase(password);
    int digit_flag = check_digit(password);
    int special_flag = check_special_characters(password);

    // Summarize the strength factors
    int strength_counters = length_flag + uppercase_flag + lowercase_flag + digit_flag + special_flag;

    // Different categories for different strengths
    if (strength_counters < 3) {
        printf("Strength: Weak\n");
        printf("No! Just no. Your password needs to be stronger.\n");
    } else if (strength_counters == 3) {
        printf("Strength: Medium\n");
        printf("Average! Consider enhancing your password with more complexity.\n");
    } else {
        printf("Strength: Strong\n");
        printf("Bravo! You have crafted a solid password.\n");
    }

    // Shields up! Suggest improvements.
    if (!length_flag) {
        printf("Tip: Use at least 8 characters.\n");
    }
    if (!uppercase_flag) {
        printf("Tip: Include at least one uppercase letter.\n");
    }
    if (!lowercase_flag) {
        printf("Tip: Include at least one lowercase letter.\n");
    }
    if (!digit_flag) {
        printf("Tip: Include at least one digit.\n");
    }
    if (!special_flag) {
        printf("Tip: Include at least one special character.\n");
    }
}