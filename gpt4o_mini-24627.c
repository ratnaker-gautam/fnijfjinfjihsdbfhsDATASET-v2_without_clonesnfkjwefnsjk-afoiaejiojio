//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function to check password strength
int check_password_strength(const char *password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    const char *special_characters = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";

    // Check for minimum and maximum length
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        printf("Password must be between %d and %d characters.\n", MIN_LENGTH, MAX_LENGTH);
        return 0; // Invalid
    }

    // Check character types
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) has_upper = 1;
        else if (islower(password[i])) has_lower = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else if (strchr(special_characters, password[i])) has_special = 1;
    }

    // Evaluate strength
    int strength_score = has_upper + has_lower + has_digit + has_special;
    
    if (strength_score == 4) {
        printf("Password strength: Strong\n");
    } else if (strength_score == 3) {
        printf("Password strength: Moderate\n");
    } else if (strength_score == 2) {
        printf("Password strength: Weak\n");
    } else {
        printf("Password strength: Very Weak\n");
    }
    
    return 1; // Valid
}

int main() {
    char password[MAX_LENGTH + 1]; // +1 for the null terminator

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from input if present
    password[strcspn(password, "\n")] = '\0';
    
    // Check password strength
    check_password_strength(password);

    return 0;
}