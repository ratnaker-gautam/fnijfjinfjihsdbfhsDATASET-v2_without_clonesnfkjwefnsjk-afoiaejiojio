//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: curious
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length, i;
    double score = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    // Check for minimum length
    if (length < 8) {
        printf("Password is too short.\n");
        return 0;
    }

    // Check for maximum length
    if (length > MAX_PASSWORD_LENGTH) {
        printf("Password is too long.\n");
        return 0;
    }

    // Check for uppercase letters
    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            score += 1;
        }
    }

    // Check for lowercase letters
    for (i = 0; i < length; i++) {
        if (islower(password[i])) {
            score += 1;
        }
    }

    // Check for numbers
    for (i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            score += 1;
        }
    }

    // Check for special characters
    for (i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            score += 1;
        }
    }

    // Calculate final score
    score /= 4;
    score *= 100;

    // Print password strength
    if (score < 25) {
        printf("Password is very weak.\n");
    } else if (score < 50) {
        printf("Password is weak.\n");
    } else if (score < 75) {
        printf("Password is moderate.\n");
    } else if (score < 100) {
        printf("Password is strong.\n");
    } else {
        printf("Password is very strong.\n");
    }

    return 0;
}