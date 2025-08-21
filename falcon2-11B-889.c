//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>

// Function to check password strength
int checkPasswordStrength(char *password) {
    // Minimum length of password
    int minLength = 8;

    // Check if password length is less than minimum length
    if (strlen(password) < minLength) {
        return 0;
    }

    // Check if password contains any lowercase characters
    if (!strpbrk(password, "abcdefghijklmnopqrstuvwxyz")) {
        return 0;
    }

    // Check if password contains any uppercase characters
    if (!strpbrk(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ")) {
        return 0;
    }

    // Check if password contains any digits
    if (!strpbrk(password, "0123456789")) {
        return 0;
    }

    // Check if password contains any special characters
    if (!strpbrk(password, "!@#$%^&*()-_=+[{]}\\|;:'\",.<>/?~")) {
        return 0;
    }

    // Check if password contains any consecutive characters
    int consecutiveCount = 0;
    for (int i = 0; i < strlen(password) - 1; i++) {
        if (password[i] == password[i + 1]) {
            consecutiveCount++;
        }
    }
    if (consecutiveCount > 2) {
        return 0;
    }

    // Password strength is at least 8 characters, contains lowercase, uppercase, digit, special character, and no consecutive characters
    return 1;
}

int main() {
    char password[100];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0'; // Remove newline character from input

    if (checkPasswordStrength(password) == 1) {
        printf("Password strength: Strong\n");
    } else {
        printf("Password strength: Weak\n");
    }

    return 0;
}