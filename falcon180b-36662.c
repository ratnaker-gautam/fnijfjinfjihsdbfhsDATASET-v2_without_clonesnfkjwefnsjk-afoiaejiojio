//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: curious
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int main() {
    char password[MAX_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);
    password[strcspn(password, "\n")] = '\0';

    int score = 0;
    int length = strlen(password);
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (c >= 'a' && c <= 'z') {
                has_lowercase = 1;
            } else {
                has_uppercase = 1;
            }
        } else if (isdigit(c)) {
            has_digit = 1;
        } else if (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*') {
            has_special = 1;
        }
    }

    score += length * 2;
    if (has_uppercase) {
        score += 5;
    }
    if (has_lowercase) {
        score += 5;
    }
    if (has_digit) {
        score += 5;
    }
    if (has_special) {
        score += 5;
    }

    if (score < 20) {
        printf("Weak Password\n");
    } else if (score < 40) {
        printf("Moderate Password\n");
    } else {
        printf("Strong Password\n");
    }

    return 0;
}