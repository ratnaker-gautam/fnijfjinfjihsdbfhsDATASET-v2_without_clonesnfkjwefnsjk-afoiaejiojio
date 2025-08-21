//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: creative
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

int main() {
    char password[100];
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0'; // Remove the newline character

    int i, min_length = 8, max_length = 20, upper_count = 0, lower_count = 0, digit_count = 0, special_count = 0, has_uppercase = 0, has_lowercase = 0, has_digit = 0, has_special = 0;

    // Check for minimum length
    if (strlen(password) < min_length) {
        printf("Password is too short.\n");
        return 0;
    }

    // Check for maximum length
    if (strlen(password) > max_length) {
        printf("Password is too long.\n");
        return 0;
    }

    // Check for uppercase letters
    for (i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            upper_count++;
        }
    }
    if (upper_count < 1) {
        has_uppercase = 0;
    } else {
        has_uppercase = 1;
    }

    // Check for lowercase letters
    for (i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            lower_count++;
        }
    }
    if (lower_count < 1) {
        has_lowercase = 0;
    } else {
        has_lowercase = 1;
    }

    // Check for digits
    for (i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            digit_count++;
        }
    }
    if (digit_count < 1) {
        has_digit = 0;
    } else {
        has_digit = 1;
    }

    // Check for special characters
    for (i = 0; i < strlen(password); i++) {
        if (isalnum(password[i])) {
            special_count++;
        }
    }
    if (special_count < 1) {
        has_special = 0;
    } else {
        has_special = 1;
    }

    // Check for password strength
    if (has_uppercase && has_lowercase && has_digit && has_special) {
        printf("Password strength: Strong\n");
    } else if (has_uppercase && has_lowercase && has_digit &&!has_special) {
        printf("Password strength: Medium\n");
    } else if (has_uppercase &&!has_lowercase && has_digit && has_special) {
        printf("Password strength: Medium\n");
    } else if (has_uppercase &&!has_lowercase &&!has_digit && has_special) {
        printf("Password strength: Medium\n");
    } else if (has_uppercase && has_lowercase &&!has_digit &&!has_special) {
        printf("Password strength: Medium\n");
    } else if (has_uppercase &&!has_lowercase &&!has_digit &&!has_special) {
        printf("Password strength: Weak\n");
    } else {
        printf("Password strength: Weak\n");
    }

    return 0;
}