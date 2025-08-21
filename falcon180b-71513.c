//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    int length = strlen(password);
    int uppercase_count = 0;
    int lowercase_count = 0;
    int digit_count = 0;
    int special_count = 0;
    int consecutive_count = 0;
    int common_pattern_count = 0;
    int total_score = 0;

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

    // Check for digits
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            digit_count++;
        }
    }

    // Check for special characters
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special_count++;
        }
    }

    // Check for consecutive characters
    for (int i = 0; i < length - 1; i++) {
        if (password[i] == password[i + 1]) {
            consecutive_count++;
        }
    }

    // Check for common patterns
    if (strstr(password, "123")!= NULL) {
        common_pattern_count++;
    }
    if (strstr(password, "qwerty")!= NULL) {
        common_pattern_count++;
    }
    if (strstr(password, "password")!= NULL) {
        common_pattern_count++;
    }

    // Calculate total score
    total_score = (uppercase_count * 3) + (lowercase_count * 2) + (digit_count * 2) + (special_count * 2) - (consecutive_count * 2) - (common_pattern_count * 10);

    // Print password strength
    if (total_score < 0) {
        printf("Very weak password\n");
    } else if (total_score < 10) {
        printf("Weak password\n");
    } else if (total_score < 20) {
        printf("Moderate password\n");
    } else if (total_score < 30) {
        printf("Strong password\n");
    } else {
        printf("Very strong password\n");
    }

    return 0;
}