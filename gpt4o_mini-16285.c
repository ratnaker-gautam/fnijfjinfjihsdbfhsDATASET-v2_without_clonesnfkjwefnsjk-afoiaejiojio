//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
int is_strong_password(const char *password);
void display_strength_message(int strength_level);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (up to %d characters): ", MAX_PASSWORD_LENGTH - 1);
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from input
    size_t length = strlen(password);
    if (length > 0 && password[length - 1] == '\n') {
        password[length - 1] = '\0';
    }

    int strength = is_strong_password(password);
    display_strength_message(strength);

    return 0;
}

// Function to determine the strength of the password
int is_strong_password(const char *password) {
    int has_upper = 0;
    int has_lower = 0;
    int has_digit = 0;
    int has_special = 0;
    int length = strlen(password);

    if (length < 8) {
        // Password is too short
        return 0; // Weak
    }

    // Iterate through each character in the password
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_upper = 1;
        } else if (islower(password[i])) {
            has_lower = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (ispunct(password[i])) {
            has_special = 1;
        }
    }

    // Evaluate strength based on collected indicators
    if (has_upper && has_lower && has_digit && has_special) {
        return 4; // Very Strong
    } else if ((has_upper + has_lower + has_digit + has_special) >= 3) {
        return 3; // Strong
    } else if ((has_upper + has_lower + has_digit + has_special) >= 2) {
        return 2; // Medium
    } else {
        return 1; // Weak
    }
}

// Function to display strength message
void display_strength_message(int strength_level) {
    switch (strength_level) {
        case 4:
            printf("\nYour password is Very Strong! 🌟\n");
            printf("Great job securing your account!\n");
            break;
        case 3:
            printf("\nYour password is Strong! 👍\n");
            printf("Keep it up, but consider adding more special characters.\n");
            break;
        case 2:
            printf("\nYour password is Medium. ⚠️\n");
            printf("Think about adding uppercase letters, digits, or special characters.\n");
            break;
        case 1:
            printf("\nYour password is Weak. ❌\n");
            printf("Please create a stronger password with a mix of characters.\n");
            break;
        default:
            printf("\nNo password entered!\n");
            break;
    }
}