//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int uppercase = 0;
    int lowercase = 0;
    int number = 0;
    int special = 0;
    int strength = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    // Check for uppercase letters
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
            break;
        }
    }

    // Check for lowercase letters
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase = 1;
            break;
        }
    }

    // Check for numbers
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            number = 1;
            break;
        }
    }

    // Check for special characters
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special = 1;
            break;
        }
    }

    // Calculate password strength
    if (length < 8) {
        printf("Password is too short.\n");
        return 1;
    } else if (length >= 8 && length < 12) {
        strength = 1;
    } else if (length >= 12 && length < 16) {
        strength = 2;
    } else if (length >= 16) {
        strength = 3;
    }

    // Check for uppercase letters
    if (!uppercase) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    // Check for lowercase letters
    if (!lowercase) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    // Check for numbers
    if (!number) {
        printf("Password must contain at least one number.\n");
        return 1;
    }

    // Check for special characters
    if (!special) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    // Print password strength
    if (strength == 1) {
        printf("Password strength: Weak\n");
    } else if (strength == 2) {
        printf("Password strength: Medium\n");
    } else if (strength == 3) {
        printf("Password strength: Strong\n");
    }

    return 0;
}