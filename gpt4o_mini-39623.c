//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: complex
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function declarations
int is_strong_password(const char *password);
int has_uppercase(const char *password);
int has_lowercase(const char *password);
int has_digit(const char *password);
int has_special_char(const char *password);
int length_check(const char *password);

int main() {
    char password[256];

    printf("Enter your password to check its strength: ");
    fgets(password, sizeof(password), stdin);

    // Remove newline character from the password if present
    password[strcspn(password, "\n")] = 0;

    // Check password strength
    int strength = is_strong_password(password);
    
    switch (strength) {
        case 0:
            printf("Your password is very weak. Try using a mix of letters, numbers, and symbols.\n");
            break;
        case 1:
            printf("Your password is weak. Consider adding more complexity.\n");
            break;
        case 2:
            printf("Your password is moderate. Good job!\n");
            break;
        case 3:
            printf("Your password is strong. Well done!\n");
            break;
        default:
            printf("Something went wrong while checking your password.\n");
            break;
    }

    return 0;
}

// Function to check if the password is strong
int is_strong_password(const char *password) {
    int strength = 0;

    if (length_check(password)) strength++;
    if (has_uppercase(password)) strength++;
    if (has_lowercase(password)) strength++;
    if (has_digit(password)) strength++;
    if (has_special_char(password)) strength++;

    return strength; // Return the strength level (0 to 5)
}

// Check for uppercase letters
int has_uppercase(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) return 1;
    }
    return 0;
}

// Check for lowercase letters
int has_lowercase(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (islower(password[i])) return 1;
    }
    return 0;
}

// Check for digits
int has_digit(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) return 1;
    }
    return 0;
}

// Check for special characters
int has_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()_+-=[]{}|;':\",.<>?/~`";
    for (int i = 0; password[i] != '\0'; i++) {
        if (strchr(special_chars, password[i])) return 1;
    }
    return 0;
}

// Check length of password
int length_check(const char *password) {
    return strlen(password) >= 8; // Minimum length check (8 characters)
}