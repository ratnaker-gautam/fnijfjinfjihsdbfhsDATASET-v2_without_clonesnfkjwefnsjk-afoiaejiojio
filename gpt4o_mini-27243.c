//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: portable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
int check_length(const char* password);
int check_uppercase(const char* password);
int check_lowercase(const char* password);
int check_numbers(const char* password);
int check_special_characters(const char* password);
void evaluate_password_strength(const char* password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter a password to check its strength: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove newline character if present
    password[strcspn(password, "\n")] = 0;

    evaluate_password_strength(password);

    return 0;
}

int check_length(const char* password) {
    return strlen(password) >= 8; // Require at least 8 characters
}

int check_uppercase(const char* password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1; // Found an uppercase letter
        }
        password++;
    }
    return 0; // No uppercase letter found
}

int check_lowercase(const char* password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1; // Found a lowercase letter
        }
        password++;
    }
    return 0; // No lowercase letter found
}

int check_numbers(const char* password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1; // Found a number
        }
        password++;
    }
    return 0; // No number found
}

int check_special_characters(const char* password) {
    const char* special_characters = "!@#$%^&*()_+-=[]{}|;':\",.<>?/";
    
    while (*password) {
        if (strchr(special_characters, *password) != NULL) {
            return 1; // Found a special character
        }
        password++;
    }
    return 0; // No special character found
}

void evaluate_password_strength(const char* password) {
    int length = check_length(password);
    int uppercase = check_uppercase(password);
    int lowercase = check_lowercase(password);
    int numbers = check_numbers(password);
    int special = check_special_characters(password);
    
    int strength_criteria = length + uppercase + lowercase + numbers + special;

    if (strength_criteria == 5) {
        printf("Your password is STRONG.\n");
    } else if (strength_criteria == 4) {
        printf("Your password is MEDIUM.\n");
    } else {
        printf("Your password is WEAK.\n");
    }

    // Detailed criteria feedback
    printf("Criteria feedback:\n");
    printf("Length (8+ chars): %s\n", length ? "✔️ Pass" : "❌ Fail");
    printf("Uppercase letters: %s\n", uppercase ? "✔️ Pass" : "❌ Fail");
    printf("Lowercase letters: %s\n", lowercase ? "✔️ Pass" : "❌ Fail");
    printf("Numbers: %s\n", numbers ? "✔️ Pass" : "❌ Fail");
    printf("Special characters: %s\n", special ? "✔️ Pass" : "❌ Fail");
}