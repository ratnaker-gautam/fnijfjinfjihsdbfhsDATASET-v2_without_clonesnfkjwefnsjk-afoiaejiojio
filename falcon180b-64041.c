//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 32

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    int length;

    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    length = strlen(password);

    int uppercase_count = 0;
    int lowercase_count = 0;
    int digit_count = 0;
    int special_count = 0;

    for (int i = 0; i < length; i++) {
        char c = password[i];

        if (isupper(c)) {
            uppercase_count++;
        } else if (islower(c)) {
            lowercase_count++;
        } else if (isdigit(c)) {
            digit_count++;
        } else if (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*') {
            special_count++;
        }
    }

    int score = 0;

    if (length >= 8) {
        score += 1;
    }

    if (uppercase_count >= 1) {
        score += 1;
    }

    if (lowercase_count >= 1) {
        score += 1;
    }

    if (digit_count >= 1) {
        score += 1;
    }

    if (special_count >= 1) {
        score += 1;
    }

    printf("Password strength score: %d\n", score);

    return 0;
}