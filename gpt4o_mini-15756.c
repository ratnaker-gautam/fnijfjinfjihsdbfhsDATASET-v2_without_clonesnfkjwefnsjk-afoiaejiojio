//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: modular
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8

// Function to check if the password contains a lowercase letter
int has_lowercase(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (islower(password[i])) {
            return 1; // Found a lowercase letter
        }
    }
    return 0; // No lowercase letter found
}

// Function to check if the password contains an uppercase letter
int has_uppercase(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) {
            return 1; // Found an uppercase letter
        }
    }
    return 0; // No uppercase letter found
}

// Function to check if the password contains a digit
int has_digit(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            return 1; // Found a digit
        }
    }
    return 0; // No digit found
}

// Function to check if the password contains a special character
int has_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    for (int i = 0; password[i] != '\0'; i++) {
        if (strchr(special_chars, password[i]) != NULL) {
            return 1; // Found a special character
        }
    }
    return 0; // No special character found
}

// Function to check the overall strength of the password
int check_password_strength(const char *password) {
    int length = strlen(password);
    
    if (length < MIN_LENGTH) {
        return 0; // Weak: too short
    }

    int checks_passed = 0;
    checks_passed += has_lowercase(password);
    checks_passed += has_uppercase(password);
    checks_passed += has_digit(password);
    checks_passed += has_special_char(password);
    
    if (checks_passed < 3) {
        return 1; // Weak
    } else if (checks_passed == 3) {
        return 2; // Moderate
    } else {
        return 3; // Strong
    }
}

// Function to print the strength of the password
void print_password_strength(int strength) {
    switch (strength) {
        case 0:
            printf("Password is too short. It must be at least %d characters long.\n", MIN_LENGTH);
            break;
        case 1:
            printf("Password strength: Weak\n");
            break;
        case 2:
            printf("Password strength: Moderate\n");
            break;
        case 3:
            printf("Password strength: Strong\n");
            break;
        default:
            printf("Error in strength evaluation.\n");
    }
}

int main() {
    char password[256];

    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from fgets
    password[strcspn(password, "\n")] = '\0';

    int strength = check_password_strength(password);
    print_password_strength(strength);
    
    return 0;
}