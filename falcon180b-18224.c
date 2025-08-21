//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <math.h>

#define MAX_PASSWORD_LENGTH 64

int main(int argc, char *argv[]) {
    char password[MAX_PASSWORD_LENGTH + 1];
    int length, i;
    bool has_uppercase = false, has_lowercase = false, has_digit = false, has_special_char = false;
    int uppercase_count = 0, lowercase_count = 0, digit_count = 0, special_char_count = 0;
    double strength = 0.0;

    printf("Enter your password: ");
    if (fgets(password, MAX_PASSWORD_LENGTH + 1, stdin) == NULL) {
        printf("Error: Password too long.\n");
        return 1;
    }
    length = strlen(password);
    if (length == 0) {
        printf("Error: Password is empty.\n");
        return 1;
    }

    // Check for uppercase letters
    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = true;
            uppercase_count++;
        }
    }

    // Check for lowercase letters
    for (i = 0; i < length; i++) {
        if (islower(password[i])) {
            has_lowercase = true;
            lowercase_count++;
        }
    }

    // Check for digits
    for (i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_digit = true;
            digit_count++;
        }
    }

    // Check for special characters
    for (i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            has_special_char = true;
            special_char_count++;
        }
    }

    strength = (double)length / 8.0;
    if (has_uppercase) {
        strength += 1.0;
    }
    if (has_lowercase) {
        strength += 1.0;
    }
    if (has_digit) {
        strength += 1.0;
    }
    if (has_special_char) {
        strength += 1.0;
    }

    printf("Password strength: %.2f/10\n", strength);
    printf("Uppercase letters: %d\n", uppercase_count);
    printf("Lowercase letters: %d\n", lowercase_count);
    printf("Digits: %d\n", digit_count);
    printf("Special characters: %d\n", special_char_count);

    return 0;
}