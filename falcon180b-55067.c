//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length, score = 0;
    char *message;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    // Check for minimum length
    if (length < 8) {
        printf("Password must be at least 8 characters long.\n");
        return 1;
    }

    // Check for uppercase letters
    if (strspn(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") == 0) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    // Check for lowercase letters
    if (strspn(password, "abcdefghijklmnopqrstuvwxyz") == 0) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    // Check for digits
    if (strspn(password, "0123456789") == 0) {
        printf("Password must contain at least one digit.\n");
        return 1;
    }

    // Check for special characters
    if (strspn(password, "!@#$%^&*()_+-=[]{}|;:,.<>?/") == 0) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    // Increase score for longer passwords
    if (length >= 12) {
        score += 3;
    } else if (length >= 10) {
        score += 2;
    } else if (length >= 8) {
        score += 1;
    }

    // Determine password strength based on score
    switch (score) {
        case 0:
            message = "Very Weak";
            break;
        case 1:
            message = "Weak";
            break;
        case 2:
            message = "Moderate";
            break;
        case 3:
            message = "Strong";
            break;
        case 4:
            message = "Very Strong";
            break;
        default:
            message = "Unknown";
            break;
    }

    printf("Password strength: %s\n", message);
    return 0;
}