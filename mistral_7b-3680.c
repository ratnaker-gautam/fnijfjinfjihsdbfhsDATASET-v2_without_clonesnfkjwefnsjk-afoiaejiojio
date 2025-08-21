//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MIN_LENGTH 8
#define MIN_DIGITS 2
#define MIN_UPPER 2
#define MIN_LOWER 2
#define MIN_SPECIAL 1

bool is_digit(char c) {
    return isdigit(c);
}

bool is_upper(char c) {
    return isupper(c);
}

bool is_lower(char c) {
    return islower(c);
}

bool is_special(char c) {
    return (strchr("!@#$%^&*()_+-=[]{}|;:,.<>/?", c) != NULL);
}

bool is_valid_password(const char *password) {
    size_t length = strlen(password);
    bool has_digits = false;
    bool has_upper = false;
    bool has_lower = false;
    bool has_special = false;

    for (size_t i = 0; i < length; ++i) {
        char c = password[i];
        if (is_digit(c)) {
            has_digits = true;
        } else if (is_upper(c)) {
            has_upper = true;
        } else if (is_lower(c)) {
            has_lower = true;
        } else if (is_special(c)) {
            has_special = true;
        }

        if (has_digits && !is_digit(c)) {
            return false;
        }
        if (has_upper && !is_upper(c)) {
            return false;
        }
        if (has_lower && !is_lower(c)) {
            return false;
        }
        if (has_special && !is_special(c)) {
            return false;
        }
    }

    return length >= MIN_LENGTH
           && has_digits
           && has_upper
           && has_lower
           && (MIN_SPECIAL > 0 ? has_special : true);
}

int main() {
    char password[128];

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    if (is_valid_password(password)) {
        printf("Your password is strong.\n");
    } else {
        printf("Your password is weak.\n");
        printf("A strong password should be at least %d characters long\n", MIN_LENGTH);
        printf("and contain at least %d digits,\n", MIN_DIGITS);
        printf("%d uppercase letters,\n", MIN_UPPER);
        printf("%d lowercase letters,\n", MIN_LOWER);
        printf("and %d special characters.\n", MIN_SPECIAL);
    }

    return 0;
}