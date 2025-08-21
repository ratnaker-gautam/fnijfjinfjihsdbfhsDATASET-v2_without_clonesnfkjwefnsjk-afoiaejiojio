//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MIN_LENGTH 8
#define MIN_DIGITS 2
#define MIN_UPPER 2
#define MIN_LOWER 2
#define MIN_SPECIAL 1

bool has_digit(char c) {
    return isdigit(c);
}

bool has_upper(char c) {
    return isupper(c);
}

bool has_lower(char c) {
    return islower(c);
}

bool has_special(char c) {
    return strchr("!@#$%^&*()_+-={[}]|\\:;\"<>,.?/~`", c) != NULL;
}

int password_strength(const char *password) {
    int length = strlen(password);
    int strength = 0;

    int digits = 0, upper = 0, lower = 0, special = 0;

    for (int i = 0; i < length; ++i) {
        char c = password[i];
        bool is_digit = has_digit(c);
        bool is_upper = has_upper(c);
        bool is_lower = has_lower(c);
        bool is_special = has_special(c);

        if (is_digit) ++digits;
        if (is_upper) ++upper;
        if (is_lower) ++lower;
        if (is_special) ++special;

        if (is_digit || is_upper || is_lower || is_special)
            ++strength;
    }

    strength += (digits >= MIN_DIGITS) ? MIN_DIGITS : (MIN_DIGITS - digits);
    strength += (upper >= MIN_UPPER) ? MIN_UPPER : (MIN_UPPER - upper);
    strength += (lower >= MIN_LOWER) ? MIN_LOWER : (MIN_LOWER - lower);
    strength += (special >= MIN_SPECIAL) ? MIN_SPECIAL : (MIN_SPECIAL - special);

    if (length >= MIN_LENGTH)
        strength += MIN_LENGTH / 2;

    return strength;
}

int main() {
    char password[128];
    int strength;

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    strength = password_strength(password);

    switch (strength) {
        case 0: printf("Weak\n"); break;
        case 1: printf("Poor\n"); break;
        case 2: printf("Average\n"); break;
        case 3: printf("Good\n"); break;
        case 4: printf("Strong\n"); break;
        default: printf("Unknown error\n");
    }

    return 0;
}