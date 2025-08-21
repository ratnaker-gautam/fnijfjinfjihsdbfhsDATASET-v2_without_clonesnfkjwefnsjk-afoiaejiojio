//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 64

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int strength = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    int length = strlen(password);

    if (length < 8) {
        printf("Weak: Password is too short.\n");
        return 1;
    } else if (length >= 8 && length <= 12) {
        printf("Average: Password is somewhat secure.\n");
        strength = 1;
    } else if (length >= 13 && length <= 16) {
        printf("Strong: Password is secure.\n");
        strength = 2;
    } else if (length > 16) {
        printf("Very strong: Password is very secure.\n");
        strength = 3;
    }

    if (strength == 0) {
        return 0;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special_char = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            if (isupper(c)) {
                has_uppercase = 1;
            } else {
                has_lowercase = 1;
            }
        } else if (isdigit(c)) {
            has_digit = 1;
        } else {
            has_special_char = 1;
        }
    }

    if (has_uppercase && has_lowercase && has_digit && has_special_char) {
        printf("Complex: Password contains a mix of uppercase letters, lowercase letters, digits, and special characters.\n");
        strength++;
    } else if (has_uppercase && has_lowercase && has_digit) {
        printf("Moderate: Password contains a mix of uppercase letters, lowercase letters, and digits.\n");
    } else if (has_uppercase && has_lowercase && has_special_char) {
        printf("Moderate: Password contains a mix of uppercase letters, lowercase letters, and special characters.\n");
    } else if (has_uppercase && has_digit) {
        printf("Moderate: Password contains a mix of uppercase letters and digits.\n");
    } else if (has_lowercase && has_special_char) {
        printf("Moderate: Password contains a mix of lowercase letters and special characters.\n");
    } else if (has_uppercase || has_lowercase || has_digit || has_special_char) {
        printf("Weak: Password contains only one type of character.\n");
    }

    return 0;
}