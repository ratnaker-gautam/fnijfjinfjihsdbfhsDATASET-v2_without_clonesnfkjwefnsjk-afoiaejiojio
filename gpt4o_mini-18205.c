//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: ephemeral
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
int check_length(const char *password);
int check_char_types(const char *password);
int check_consecutive_chars(const char *password);
void display_strength(int score);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (maximum length %d characters): ", MAX_PASSWORD_LENGTH - 1);
    
    // Read the password from user input
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove trailing newline character
    password[strcspn(password, "\n")] = 0;

    // Check password strength
    int length_valid = check_length(password);
    int char_types_valid = check_char_types(password);
    int consecutive_valid = check_consecutive_chars(password);

    // Calculate strength score
    int strength_score = length_valid + char_types_valid + consecutive_valid;
    
    // Display the result
    printf("Your password strength score is: %d\n", strength_score);
    display_strength(strength_score);

    return 0;
}

// Check if password length is sufficient
int check_length(const char *password) {
    if (strlen(password) < 8) {
        printf("Password is too short. It must be at least 8 characters long.\n");
        return 0; // not valid
    }
    return 1; // valid
}

// Check character types: upper, lower, digit, special
int check_char_types(const char *password) {
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    
    for (size_t i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) has_upper = 1;
        else if (islower(password[i])) has_lower = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else has_special = 1; // any other character is considered special
    }

    if (has_upper && has_lower && has_digit && has_special) {
        return 2; // strong
    } else if ((has_upper && has_lower && has_digit) || 
               (has_upper && has_lower && has_special) ||
               (has_upper && has_digit && has_special) || 
               (has_lower && has_digit && has_special)) {
        return 1; // medium
    } else {
        printf("Password must include at least one uppercase letter, one lowercase letter, one digit, and one special character.\n");
        return 0; // weak
    }
}

// Check for consecutive characters
int check_consecutive_chars(const char *password) {
    for (size_t i = 0; i < strlen(password) - 1; i++) {
        if (password[i] == password[i + 1]) {
            printf("Password contains consecutive repeated characters: %c%c\n", password[i], password[i + 1]);
            return 0; // not valid
        }
    }
    return 1; // valid
}

// Display password strength message
void display_strength(int score) {
    if (score == 0) {
        printf("Your password is weak. Please consider reworking it.\n");
    } else if (score == 1) {
        printf("Your password is moderate. It could use some improvement.\n");
    } else if (score == 2) {
        printf("Your password is strong! Great job!\n");
    } else {
        printf("Unexpected score value. Please check the input.\n");
    }
}