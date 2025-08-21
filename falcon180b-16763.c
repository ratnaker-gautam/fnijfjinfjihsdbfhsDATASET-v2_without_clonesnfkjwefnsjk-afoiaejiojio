//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH];
    int length, i, score = 0;

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    // Check for length
    if (length < 8) {
        printf("Password is too short\n");
        return 0;
    }

    // Check for lowercase letters
    if (!strchr(password, 'a')) {
        printf("Password must contain at least one lowercase letter\n");
        return 0;
    }

    // Check for uppercase letters
    if (!strchr(password, 'A')) {
        printf("Password must contain at least one uppercase letter\n");
        return 0;
    }

    // Check for digits
    if (!strchr(password, '0')) {
        printf("Password must contain at least one digit\n");
        return 0;
    }

    // Check for special characters
    if (!strchr(password, '!') &&!strchr(password, '@') &&!strchr(password, '#') &&!strchr(password, '$') &&!strchr(password, '%') &&!strchr(password, '&') &&!strchr(password, '*')) {
        printf("Password must contain at least one special character\n");
        return 0;
    }

    // Calculate score
    for (i = 0; i < length; i++) {
        if (isalpha(password[i])) {
            score += 1;
        } else if (isdigit(password[i])) {
            score += 2;
        } else {
            score += 3;
        }
    }

    // Print score
    printf("Password strength score: %d\n", score);

    return 0;
}