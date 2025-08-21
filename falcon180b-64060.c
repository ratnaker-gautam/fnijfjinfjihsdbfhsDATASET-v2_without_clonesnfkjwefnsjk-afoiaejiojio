//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH];
    int length, i;

    // Get password from user
    printf("Enter password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    // Check for minimum length
    if (length < 8) {
        printf("Password is too short.\n");
        return 1;
    }

    // Check for lowercase characters
    if (!strchr(password, 'a')) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    // Check for uppercase characters
    if (!strchr(password, 'A')) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    // Check for numbers
    if (!strchr(password, '0')) {
        printf("Password must contain at least one number.\n");
        return 1;
    }

    // Check for special characters
    if (!strchr(password, '!') &&!strchr(password, '@') &&
       !strchr(password, '#') &&!strchr(password, '$') &&
       !strchr(password, '%') &&!strchr(password, '^') &&
       !strchr(password, '&') &&!strchr(password, '*')) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    // Check for consecutive characters
    for (i = 0; i < length - 2; i++) {
        if (tolower(password[i]) == tolower(password[i+1]) &&
            tolower(password[i+1]) == tolower(password[i+2])) {
            printf("Password must not contain consecutive characters.\n");
            return 1;
        }
    }

    // Check for repeated characters
    for (i = 0; i < length - 1; i++) {
        if (password[i] == password[i+1]) {
            printf("Password must not contain repeated characters.\n");
            return 1;
        }
    }

    // Password is strong enough
    printf("Password is strong enough.\n");
    return 0;
}