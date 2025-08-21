//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: curious
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH + 1];
    int length, score = 0;

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH + 1, stdin);
    length = strlen(password);

    // Check for minimum length
    if (length < 8) {
        printf("Weak password: Minimum length should be 8 characters.\n");
        return 0;
    }

    // Check for uppercase letters
    if (!strchr(password, 'A')) {
        printf("Weak password: Password should contain at least one uppercase letter.\n");
        return 0;
    }

    // Check for lowercase letters
    if (!strchr(password, 'a')) {
        printf("Weak password: Password should contain at least one lowercase letter.\n");
        return 0;
    }

    // Check for digits
    if (!strchr(password, '0')) {
        printf("Weak password: Password should contain at least one digit.\n");
        return 0;
    }

    // Check for special characters
    if (!strchr(password, '!') &&!strchr(password, '@') &&!strchr(password, '#') &&!strchr(password, '$') &&
       !strchr(password, '%') &&!strchr(password, '&') &&!strchr(password, '*') &&!strchr(password, '?')) {
        printf("Weak password: Password should contain at least one special character.\n");
        return 0;
    }

    // Calculate password strength score
    if (length >= 8 && length <= 12) {
        score += 1;
    } else if (length >= 13 && length <= 16) {
        score += 2;
    } else if (length >= 17) {
        score += 3;
    }

    if (strchr(password, 'A')) {
        score += 1;
    }

    if (strchr(password, 'a')) {
        score += 1;
    }

    if (strchr(password, '0')) {
        score += 1;
    }

    if (strchr(password, '!') || strchr(password, '@') || strchr(password, '#') || strchr(password, '$') ||
        strchr(password, '%') || strchr(password, '&') || strchr(password, '*') || strchr(password, '?')) {
        score += 1;
    }

    printf("Password strength score: %d\n", score);

    return 0;
}