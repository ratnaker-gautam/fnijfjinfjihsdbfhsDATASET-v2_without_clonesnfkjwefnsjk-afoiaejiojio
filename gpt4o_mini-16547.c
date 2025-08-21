//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototype declarations
int isStrongPassword(const char *password);
int hasUpperCase(const char *password);
int hasLowerCase(const char *password);
int hasDigit(const char *password);
int hasSpecialCharacter(const char *password);

const char *specialChars = "!@#$%^&*()-_=+[]{}|;:,.<>?";

int main() {
    char password[100];
    
    printf("Welcome to the C Password Strength Checker!\n");
    printf("Please enter a password to check its strength:\n");
    
    // Read the password input from the user
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0'; // Remove trailing newline

    // Check the strength of the input password
    if (isStrongPassword(password)) {
        printf("Password: '%s' is strong!\n", password);
    } else {
        printf("Password: '%s' is weak, please consider improving it.\n", password);
    }
    
    return 0;
}

// Function to determine if a password is strong
int isStrongPassword(const char *password) {
    return strlen(password) >= 8 && 
           hasUpperCase(password) && 
           hasLowerCase(password) && 
           hasDigit(password) && 
           hasSpecialCharacter(password);
}

// Function to check for uppercase letters
int hasUpperCase(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1; // True: At least one uppercase letter found
        }
        password++;
    }
    return 0; // False: No uppercase letters found
}

// Function to check for lowercase letters
int hasLowerCase(const char *password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1; // True: At least one lowercase letter found
        }
        password++;
    }
    return 0; // False: No lowercase letters found
}

// Function to check for digits
int hasDigit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1; // True: At least one digit found
        }
        password++;
    }
    return 0; // False: No digits found
}

// Function to check for special characters
int hasSpecialCharacter(const char *password) {
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1; // True: At least one special character found
        }
        password++;
    }
    return 0; // False: No special characters found
}

// Helper function to print the password strength criteria
void printCriteria() {
    printf("Criteria for a strong password:\n");
    printf("1. At least 8 characters long\n");
    printf("2. Contains at least one uppercase letter\n");
    printf("3. Contains at least one lowercase letter\n");
    printf("4. Contains at least one digit\n");
    printf("5. Contains at least one special character: %s\n", specialChars);
}