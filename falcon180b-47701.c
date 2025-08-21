//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: multivariable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length, uppercase = 0, lowercase = 0, number = 0, special = 0;

    printf("Enter a password to check its strength: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    // Check for uppercase letters
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase++;
        }
    }

    // Check for lowercase letters
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase++;
        }
    }

    // Check for numbers
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            number++;
        }
    }

    // Check for special characters
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special++;
        }
    }

    int score = 0;
    if (uppercase > 0) {
        score += 1;
    }

    if (lowercase > 0) {
        score += 1;
    }

    if (number > 0) {
        score += 1;
    }

    if (special > 0) {
        score += 1;
    }

    if (length >= 8) {
        score += 1;
    }

    if (length >= 12) {
        score += 1;
    }

    if (length >= 16) {
        score += 1;
    }

    printf("Password strength score: %d\n", score);

    return 0;
}