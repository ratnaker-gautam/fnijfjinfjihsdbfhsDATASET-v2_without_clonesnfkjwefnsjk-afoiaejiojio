//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 64

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int uppercase_count = 0;
    int lowercase_count = 0;
    int number_count = 0;
    int special_char_count = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    // Check for uppercase letters
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase_count++;
        }
    }

    // Check for lowercase letters
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase_count++;
        }
    }

    // Check for numbers
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            number_count++;
        }
    }

    // Check for special characters
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special_char_count++;
        }
    }

    int score = 0;

    // Calculate the password strength score
    if (length >= 8) {
        score += 2;
    }
    if (uppercase_count > 0) {
        score += 1;
    }
    if (lowercase_count > 0) {
        score += 1;
    }
    if (number_count > 0) {
        score += 1;
    }
    if (special_char_count > 0) {
        score += 1;
    }

    printf("Your password strength score is: %d\n", score);

    return 0;
}