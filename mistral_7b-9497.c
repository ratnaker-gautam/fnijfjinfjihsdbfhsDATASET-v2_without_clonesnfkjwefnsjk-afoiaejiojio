//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define MIN_LENGTH 8
#define WEAK 0
#define MODERATE 1
#define STRONG 2
#define VERY_STRONG 3

int check_password_strength(char *password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    for (int i = 0; password[i]; i++) {
        if (isdigit(password[i])) has_digit = 1;
        if (isalpha(password[i])) {
            if (islower(password[i])) has_lower = 1;
            if (isupper(password[i])) has_upper = 1;
        }
        if (strchr("!@#$%^&*()_+-={}[]|\\:;\"<>,.?/~`", password[i])) has_special = 1;
    }

    if (length < MIN_LENGTH) return WEAK;
    if (has_upper && has_lower && (has_digit || has_special)) return MODERATE;
    if (length > MIN_LENGTH && (has_digit && has_special) && (has_upper || has_lower)) return STRONG;

    return VERY_STRONG;
}

int main() {
    char password[128];
    int strength;

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    strength = check_password_strength(password);

    switch (strength) {
        case WEAK:
            printf("Your password is weak.\n");
            break;
        case MODERATE:
            printf("Your password is moderate.\n");
            break;
        case STRONG:
            printf("Your password is strong.\n");
            break;
        case VERY_STRONG:
            printf("Your password is very strong.\n");
            break;
        default:
            printf("Error in password strength checker.\n");
            break;
    }

    return 0;
}