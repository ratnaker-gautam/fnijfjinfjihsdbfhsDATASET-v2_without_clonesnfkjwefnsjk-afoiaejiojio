//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
int check_length(const char *password);
int check_uppercase(const char *password);
int check_lowercase(const char *password);
int check_digit(const char *password);
int check_special_char(const char *password);
void evaluate_password_strength(const char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    // Remove newline character if exists
    password[strcspn(password, "\n")] = 0;

    evaluate_password_strength(password);

    return 0;
}

// Function to check if password length is sufficient
int check_length(const char *password) {
    int length = strlen(password);
    return length >= 8; // Minimum length of 8
}

// Function to check if password contains uppercase letters
int check_uppercase(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1; // Uppercase letter found
        }
        password++;
    }
    return 0; // No uppercase letter found
}

// Function to check if password contains lowercase letters
int check_lowercase(const char *password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1; // Lowercase letter found
        }
        password++;
    }
    return 0; // No lowercase letter found
}

// Function to check if password contains digits
int check_digit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1; // Digit found
        }
        password++;
    }
    return 0; // No digit found
}

// Function to check if password contains special characters
int check_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{};:'\",.<>?/`~";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1; // Special character found
        }
        password++;
    }
    return 0; // No special character found
}

// Function to evaluate the overall strength of the password
void evaluate_password_strength(const char *password) {
    int length_valid = check_length(password);
    int upper_valid = check_uppercase(password);
    int lower_valid = check_lowercase(password);
    int digit_valid = check_digit(password);
    int special_valid = check_special_char(password);

    int strength_score = length_valid + upper_valid + lower_valid + digit_valid + special_valid;

    printf("\nPassword Strength Evaluation:\n");
    
    if (length_valid) {
        printf("- Length is sufficient (>= 8 characters)\n");
    } else {
        printf("- Length is insufficient (< 8 characters)\n");
    }

    if (upper_valid) {
        printf("- Contains uppercase letters\n");
    } else {
        printf("- Does not contain uppercase letters\n");
    }

    if (lower_valid) {
        printf("- Contains lowercase letters\n");
    } else {
        printf("- Does not contain lowercase letters\n");
    }

    if (digit_valid) {
        printf("- Contains digits\n");
    } else {
        printf("- Does not contain digits\n");
    }

    if (special_valid) {
        printf("- Contains special characters\n");
    } else {
        printf("- Does not contain special characters\n");
    }

    // Final password strength assessment
    if (strength_score <= 2) {
        printf("\nYour password is weak.\n");
    } else if (strength_score == 3) {
        printf("\nYour password is moderate.\n");
    } else {
        printf("\nYour password is strong!\n");
    }
}