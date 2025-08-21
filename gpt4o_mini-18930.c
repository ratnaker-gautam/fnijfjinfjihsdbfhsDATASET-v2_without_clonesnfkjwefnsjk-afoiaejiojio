//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: modular
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
int is_length_valid(const char *password);
int has_uppercase(const char *password);
int has_lowercase(const char *password);
int has_digit(const char *password);
int has_special_char(const char *password);
void evaluate_password_strength(const char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter a password to check its strength: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove the newline character if it exists
    password[strcspn(password, "\n")] = 0;

    evaluate_password_strength(password);
    
    return 0;
}

// Function to evaluate the validity of password length
int is_length_valid(const char *password) {
    return strlen(password) >= 8;
}

// Function to check if password has at least one uppercase letter
int has_uppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if password has at least one lowercase letter
int has_lowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if password has at least one digit
int has_digit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if password has at least one special character
int has_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{};:'\"\\|,.<>?/";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to evaluate the overall strength of the password
void evaluate_password_strength(const char *password) {
    int score = 0;

    if (is_length_valid(password)) {
        score++;
    }
    if (has_uppercase(password)) {
        score++;
    }
    if (has_lowercase(password)) {
        score++;
    }
    if (has_digit(password)) {
        score++;
    }
    if (has_special_char(password)) {
        score++;
    }

    printf("Password strength score: %d/5\n", score);

    // Determine password strength based on the score
    if (score == 5) {
        printf("Password is strong.\n");
    } else if (score == 4) {
        printf("Password is medium.\n");
    } else if (score == 3) {
        printf("Password is weak.\n");
    } else {
        printf("Password is very weak. Consider strengthening it.\n");
    }
}