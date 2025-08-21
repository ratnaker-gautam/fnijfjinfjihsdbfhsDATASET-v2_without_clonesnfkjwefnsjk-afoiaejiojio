//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function declarations
int is_strong_password(const char *password);
void get_password(char *password);
void display_strength(int strength);

int main() {
    char password[MAX_LENGTH];
    int strength;

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter a password (maximum %d characters):\n", MAX_LENGTH - 1);
    
    get_password(password);
    strength = is_strong_password(password);
    
    display_strength(strength);
    
    return 0;
}

// Function to read the password securely
void get_password(char *password) {
    fgets(password, MAX_LENGTH, stdin);
    password[strcspn(password, "\n")] = '\0'; // Remove newline character
}

// Function to evaluate the strength of a password
int is_strong_password(const char *password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    const char *special_characters = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/";

    if (length < 8) return 0; // Weak

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) has_upper = 1;
        else if (islower(password[i])) has_lower = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else if (strchr(special_characters, password[i])) has_special = 1;
    }

    // Calculate strength level
    int strength = has_upper + has_lower + has_digit + has_special;

    // Return strength level where 1 = weak, 2 = moderate, 3 = strong, and 4 = very strong
    switch (strength) {
        case 1: return 1; // Weak
        case 2: return 2; // Moderate
        case 3: return 3; // Strong
        case 4: return 4; // Very Strong
        default: return 0; // Weak
    }
}

// Function to display strength categories
void display_strength(int strength) {
    switch (strength) {
        case 0:
            printf("Your password is too short. Please use at least 8 characters.\n");
            break;
        case 1:
            printf("Your password is weak. Consider making it stronger by adding uppercase letters, digits, and special characters.\n");
            break;
        case 2:
            printf("Your password is moderate. You can enhance its strength by mixing in more character types.\n");
            break;
        case 3:
            printf("Your password is strong! Great job!\n");
            break;
        case 4:
            printf("Your password is very strong! Excellent security!\n");
            break;
        default:
            printf("An unexpected error occurred.\n");
            break;
    }
}