//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function prototypes
int check_length(char *password);
int check_uppercase(char *password);
int check_lowercase(char *password);
int check_digit(char *password);
int check_special(char *password);
void assess_strength(int length, int upper, int lower, int digit, int special);

int main() {
    char password[MAX_LENGTH + 1]; // +1 for null terminator
    
    printf("Enter a password (8 to 20 characters): ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline character
    
    // Check password strength
    int length = check_length(password);
    int upper = check_uppercase(password);
    int lower = check_lowercase(password);
    int digit = check_digit(password);
    int special = check_special(password);
    
    // Assess the overall strength
    assess_strength(length, upper, lower, digit, special);
    
    return 0;
}

int check_length(char *password) {
    int len = strlen(password);
    if (len >= MIN_LENGTH && len <= MAX_LENGTH) {
        return 1; // Length is valid
    }
    return 0; // Invalid length
}

int check_uppercase(char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) {
            return 1; // At least one uppercase letter found
        }
    }
    return 0; // No uppercase letters
}

int check_lowercase(char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (islower(password[i])) {
            return 1; // At least one lowercase letter found
        }
    }
    return 0; // No lowercase letters
}

int check_digit(char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            return 1; // At least one digit found
        }
    }
    return 0; // No digits
}

int check_special(char *password) {
    char special_chars[] = "!@#$%^&*()-_=+[]{}|;:',.<>?/";
    for (int i = 0; password[i] != '\0'; i++) {
        if (strchr(special_chars, password[i]) != NULL) {
            return 1; // At least one special character found
        }
    }
    return 0; // No special characters
}

void assess_strength(int length, int upper, int lower, int digit, int special) {
    if (length && upper && lower && digit && special) {
        printf("Password strength: Strong\n");
    } else if ((length && upper && lower && (digit || special)) ||
               (length && (upper || lower) && digit && special)) {
        printf("Password strength: Medium\n");
    } else {
        printf("Password strength: Weak\n");
    }
    
    // Additional advice
    if (!length) {
        printf("Tip: Your password must be between %d to %d characters.\n", MIN_LENGTH, MAX_LENGTH);
    }
    if (!upper) {
        printf("Tip: Include at least one uppercase letter (A-Z).\n");
    }
    if (!lower) {
        printf("Tip: Include at least one lowercase letter (a-z).\n");
    }
    if (!digit) {
        printf("Tip: Include at least one digit (0-9).\n");
    }
    if (!special) {
        printf("Tip: Include at least one special character (e.g., !@#$%^&*).\n");
    }
}