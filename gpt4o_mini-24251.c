//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function to check the length of the password
int is_valid_length(const char* password) {
    int len = strlen(password);
    return len >= MIN_LENGTH && len <= MAX_LENGTH;
}

// Function to check if the password includes uppercase letters
int has_uppercase(const char* password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if the password includes lowercase letters
int has_lowercase(const char* password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if the password includes digits
int has_digit(const char* password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if the password includes special characters
int has_special_char(const char* password) {
    const char* special_chars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to determine password strength
const char* assess_password_strength(const char* password) {
    // Check length
    if (!is_valid_length(password)) {
        return "Invalid length. Password must be between 8 and 20 characters.";
    }

    // Check for required criteria
    int upper = has_uppercase(password);
    int lower = has_lowercase(password);
    int digit = has_digit(password);
    int special = has_special_char(password);
    
    int criteria_met = upper + lower + digit + special; 

    if (criteria_met == 4) {
        return "Strong Password";
    } else if (criteria_met == 3) {
        return "Moderate Password";
    } else {
        return "Weak Password";
    }
}

int main() {
    char password[128];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (between 8 and 20 characters): ");
    
    // Input password from the user
    fgets(password, sizeof(password), stdin);
    // To remove newline character
    password[strcspn(password, "\n")] = 0;

    // Analyze the strength of the password using the criteria defined
    const char* strength = assess_password_strength(password);
    
    // Print the result
    printf("Your password strength assessment: %s\n", strength);
    return 0;
}