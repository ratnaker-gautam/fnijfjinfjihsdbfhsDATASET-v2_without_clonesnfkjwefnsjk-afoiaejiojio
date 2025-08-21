//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length, i;
    int uppercase = 0, lowercase = 0, digit = 0, special = 0;
    int score = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    // Check for uppercase letters
    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
            break;
        }
    }

    // Check for lowercase letters
    for (i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase = 1;
            break;
        }
    }

    // Check for digits
    for (i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            digit = 1;
            break;
        }
    }

    // Check for special characters
    for (i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special = 1;
            break;
        }
    }

    // Calculate password strength score
    if (length <= 6) {
        score = 0;
    } else if (length <= 10) {
        score = 1;
    } else if (length <= 15) {
        score = 2;
    } else {
        score = 3;
    }

    if (uppercase && lowercase) {
        score++;
    }

    if (digit) {
        score++;
    }

    if (special) {
        score++;
    }

    printf("Password strength score: %d\n", score);

    return 0;
}