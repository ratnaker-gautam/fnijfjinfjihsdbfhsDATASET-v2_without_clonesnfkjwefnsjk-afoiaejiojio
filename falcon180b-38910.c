//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1024

int check_password_strength(char *password) {
    int length = strlen(password);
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
        } else if (!isalnum(c)) {
            has_special_char = 1;
        }
    }

    int score = 0;
    if (length >= 8) {
        score += 1;
    }
    if (has_uppercase) {
        score += 1;
    }
    if (has_lowercase) {
        score += 1;
    }
    if (has_digit) {
        score += 1;
    }
    if (has_special_char) {
        score += 1;
    }

    if (score >= 3) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return score;
}

int main() {
    char password[MAX_LENGTH];
    printf("Enter a password: ");
    fgets(password, MAX_LENGTH, stdin);
    int strength = check_password_strength(password);
    return 0;
}