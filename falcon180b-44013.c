//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH];
    int length, score = 0;

    printf("Welcome to the Password Strength Checker 3000!\n");
    printf("Please enter your password:\n");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    // Check for length
    if (length < 8) {
        printf("Password is too short.\n");
        return 1;
    }

    // Check for uppercase letters
    if (strcspn(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") == length) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    // Check for lowercase letters
    if (strcspn(password, "abcdefghijklmnopqrstuvwxyz") == length) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    // Check for numbers
    if (strcspn(password, "0123456789") == length) {
        printf("Password must contain at least one number.\n");
        return 1;
    }

    // Check for special characters
    if (strcspn(password, "!@#$%^&*()_+") == length) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    // Calculate password strength
    if (length >= 8 && length <= 12) {
        score = 1;
    } else if (length >= 13 && length <= 16) {
        score = 2;
    } else if (length > 16) {
        score = 3;
    }

    // Print password strength
    printf("Your password strength is %d out of 3.\n", score);

    return 0;
}