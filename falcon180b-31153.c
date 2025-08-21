//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH];
    int length, score = 0;

    printf("Enter a password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    // Check for length
    if (length < 8) {
        printf("Password is too short.\n");
        return 1;
    }

    // Check for uppercase letters
    if (!strchr(password, 'A')) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    // Check for lowercase letters
    if (!strchr(password, 'a')) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    // Check for digits
    if (!strchr(password, '0')) {
        printf("Password must contain at least one digit.\n");
        return 1;
    }

    // Check for special characters
    if (!strchr(password, '!') &&!strchr(password, '@') &&!strchr(password, '#') &&!strchr(password, '$') &&!strchr(password, '%') &&!strchr(password, '^') &&!strchr(password, '&') &&!strchr(password, '*') &&!strchr(password, '(') &&!strchr(password, ')') &&!strchr(password, '-') &&!strchr(password, '+') &&!strchr(password, '=')) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    // Calculate score
    if (length >= 8 && length <= 12) {
        score += 1;
    }
    if (length > 12) {
        score += 2;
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
    if (strchr(password, '!') || strchr(password, '@') || strchr(password, '#') || strchr(password, '$') || strchr(password, '%') || strchr(password, '^') || strchr(password, '&') || strchr(password, '*') || strchr(password, '(') || strchr(password, ')') || strchr(password, '-') || strchr(password, '+') || strchr(password, '=')) {
        score += 1;
    }

    // Print score
    printf("Password strength: ");
    for (int i = 0; i < 5; i++) {
        if (score >= i) {
            printf("*");
        } else {
            printf(" ");
        }
    }
    printf("\n");

    return 0;
}