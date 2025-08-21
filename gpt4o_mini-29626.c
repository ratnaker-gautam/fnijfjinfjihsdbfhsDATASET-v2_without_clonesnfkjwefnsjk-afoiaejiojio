//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: complete
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function declarations
int check_length(const char *password);
int check_uppercase(const char *password);
int check_lowercase(const char *password);
int check_digit(const char *password);
int check_special_char(const char *password);
void evaluate_password(const char *password);

int main() {
    char password[MAX_LENGTH + 1];

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    // Remove trailing newline character
    password[strcspn(password, "\n")] = 0;

    evaluate_password(password);
    
    return 0;
}

// Function to check password length
int check_length(const char *password) {
    int length = strlen(password);
    return (length >= MIN_LENGTH && length <= MAX_LENGTH);
}

// Function to check for at least one uppercase letter
int check_uppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for at least one lowercase letter
int check_lowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for at least one digit
int check_digit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for at least one special character
int check_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{};:'\"\\|,.<>?/`~";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to evaluate the password strength
void evaluate_password(const char *password) {
    if (!check_length(password)) {
        printf("Password must be between %d and %d characters.\n", MIN_LENGTH, MAX_LENGTH);
    } else if (!check_uppercase(password)) {
        printf("Password must contain at least one uppercase letter.\n");
    } else if (!check_lowercase(password)) {
        printf("Password must contain at least one lowercase letter.\n");
    } else if (!check_digit(password)) {
        printf("Password must contain at least one digit.\n");
    } else if (!check_special_char(password)) {
        printf("Password must contain at least one special character.\n");
    } else {
        printf("Your password is strong!\n");
    }
}