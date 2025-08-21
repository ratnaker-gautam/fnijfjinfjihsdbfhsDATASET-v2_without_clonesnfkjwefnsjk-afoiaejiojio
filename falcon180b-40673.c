//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 1024

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int score = 0;
    int lowercase = 0;
    int uppercase = 0;
    int digit = 0;
    int special = 0;

    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    // Check for minimum length
    if (length < 8) {
        printf("Password too short.\n");
        return 1;
    }

    // Check for lowercase letters
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase = 1;
            break;
        }
    }

    // Check for uppercase letters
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

    // Calculate password strength score
    if (length >= 12) {
        score += 1;
    }
    if (lowercase) {
        score += 1;
    }
    if (uppercase) {
        score += 1;
    }
    if (digit) {
        score += 1;
    }
    if (special) {
        score += 1;
    }

    // Print password strength score
    printf("Password strength score: %d\n", score);

    return 0;
}