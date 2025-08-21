//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH];
    int length, score = 0;

    printf("Enter a password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    // Check for minimum length
    if (length < 8) {
        printf("Password is too short.\n");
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

    // Check for numbers
    if (strspn(password, "0123456789") == 0) {
        printf("Password must contain at least one number.\n");
        return 1;
    }

    // Check for special characters
    if (strspn(password, "!@#$%^&*()_+-=[]{}|;:,.<>?") == 0) {
        printf("Password should contain special characters.\n");
        return 1;
    }

    // Calculate password strength score
    if (length > 8 && length <= 12) {
        score += 1;
    }
    if (strspn(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") > 0) {
        score += 1;
    }
    if (strspn(password, "abcdefghijklmnopqrstuvwxyz") > 0) {
        score += 1;
    }
    if (strspn(password, "0123456789") > 0) {
        score += 1;
    }
    if (strspn(password, "!@#$%^&*()_+-=[]{}|;:,.<>?") > 0) {
        score += 1;
    }

    // Print password strength score
    if (score == 0) {
        printf("Password is very weak.\n");
    } else if (score == 1) {
        printf("Password is weak.\n");
    } else if (score == 2) {
        printf("Password is moderate.\n");
    } else if (score == 3) {
        printf("Password is strong.\n");
    } else if (score == 4) {
        printf("Password is very strong.\n");
    }

    return 0;
}