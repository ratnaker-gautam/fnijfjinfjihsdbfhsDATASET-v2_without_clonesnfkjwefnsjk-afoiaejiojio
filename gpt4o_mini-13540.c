//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function to check password strength
const char* check_password_strength(const char* password) {
    int length = strlen(password);
    
    // Criteria counters
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    // Special characters
    const char* special_chars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    
    // Validate password length
    if (length < 8) {
        return "Weak: Password is too short (minimum 8 characters).";
    }

    // Evaluate the password
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_upper = 1;
        } else if (islower(password[i])) {
            has_lower = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (strchr(special_chars, password[i]) != NULL) {
            has_special = 1;
        }
    }

    // Check the strength criteria
    int strength_points = has_upper + has_lower + has_digit + has_special;

    if (strength_points < 2) {
        return "Weak: Password should include a mix of letters, numbers, and special characters.";
    } else if (strength_points == 2) {
        return "Medium: Good combination, but could be improved.";
    } else {
        return "Strong: Great password! It has a good mix of characters.";
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    // User input for password
    printf("Enter your password (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    fgets(password, sizeof(password), stdin);

    // Remove newline character from fgets
    password[strcspn(password, "\n")] = 0;

    // Check password strength
    const char* result = check_password_strength(password);
    
    // Display the result
    printf("Password strength assessment: %s\n", result);
    
    return 0;
}