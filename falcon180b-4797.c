//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define PASSWORD_MIN_LENGTH 8

int main() {
    char password[100];
    int length, uppercase = 0, lowercase = 0, number = 0, special = 0, score = 0;
    char *special_chars = "!@#$%^&*()_+";

    printf("Enter a password: ");
    fgets(password, 100, stdin);
    length = strlen(password);

    // Check for minimum length
    if (length < PASSWORD_MIN_LENGTH) {
        printf("Password is too short.\n");
        return 1;
    }

    // Check for uppercase letters
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
        }
    }

    // Check for lowercase letters
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase = 1;
        }
    }

    // Check for numbers
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            number = 1;
        }
    }

    // Check for special characters
    for (int i = 0; i < length; i++) {
        if (strchr(special_chars, password[i])!= NULL) {
            special = 1;
        }
    }

    // Calculate password strength score
    if (length > 12) {
        score += 1;
    }
    if (uppercase) {
        score += 1;
    }
    if (lowercase) {
        score += 1;
    }
    if (number) {
        score += 1;
    }
    if (special) {
        score += 1;
    }

    // Print password strength score
    printf("Password strength score: %d\n", score);

    return 0;
}