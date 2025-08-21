//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH+1];
    int length = 0;
    int lowercase = 0;
    int uppercase = 0;
    int digit = 0;
    int special = 0;
    int strength = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH+1, stdin);
    length = strlen(password);

    // Check for lowercase characters
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase = 1;
            break;
        }
    }

    // Check for uppercase characters
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
            break;
        }
    }

    // Check for digits
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            digit = 1;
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
        printf("Weak\n");
        strength = 1;
    } else if (length >= 8 && length < 12) {
        if (lowercase && uppercase && digit) {
            printf("Moderate\n");
            strength = 2;
        } else {
            printf("Weak\n");
            strength = 1;
        }
    } else if (length >= 12) {
        if (lowercase && uppercase && digit && special) {
            printf("Strong\n");
            strength = 3;
        } else {
            printf("Moderate\n");
            strength = 2;
        }
    }

    return 0;
}