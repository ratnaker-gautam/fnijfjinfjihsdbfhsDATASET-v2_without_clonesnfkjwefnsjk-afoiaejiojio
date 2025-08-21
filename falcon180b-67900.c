//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define PASSWORD_LENGTH_MIN 8
#define PASSWORD_LENGTH_MAX 32
#define PASSWORD_COMPLEXITY_MIN 3
#define PASSWORD_COMPLEXITY_MAX 5

enum {
    LOWERCASE = 1,
    UPPERCASE = 2,
    NUMERIC = 4,
    SPECIAL = 8
};

bool is_lowercase(char c) {
    return (c >= 'a' && c <= 'z');
}

bool is_uppercase(char c) {
    return (c >= 'A' && c <= 'Z');
}

bool is_numeric(char c) {
    return (c >= '0' && c <= '9');
}

bool is_special(char c) {
    return (!is_lowercase(c) &&!is_uppercase(c) &&!is_numeric(c));
}

int get_password_complexity(char *password) {
    int complexity = 0;
    int length = strlen(password);

    if (length < PASSWORD_LENGTH_MIN) {
        printf("Password length must be at least %d characters.\n", PASSWORD_LENGTH_MIN);
        return -1;
    }

    if (length > PASSWORD_LENGTH_MAX) {
        printf("Password length must be at most %d characters.\n", PASSWORD_LENGTH_MAX);
        return -1;
    }

    if (!is_lowercase(password[0])) {
        complexity += LOWERCASE;
    }

    if (!is_uppercase(password[0])) {
        complexity += UPPERCASE;
    }

    if (!is_numeric(password[0])) {
        complexity += NUMERIC;
    }

    if (!is_special(password[0])) {
        complexity += SPECIAL;
    }

    for (int i = 1; i < length; i++) {
        if (is_lowercase(password[i])) {
            complexity += LOWERCASE;
        }

        if (is_uppercase(password[i])) {
            complexity += UPPERCASE;
        }

        if (is_numeric(password[i])) {
            complexity += NUMERIC;
        }

        if (is_special(password[i])) {
            complexity += SPECIAL;
        }
    }

    if (complexity < PASSWORD_COMPLEXITY_MIN) {
        printf("Password must contain at least %d different types of characters.\n", PASSWORD_COMPLEXITY_MIN);
        return -1;
    }

    if (complexity > PASSWORD_COMPLEXITY_MAX) {
        printf("Password must contain at most %d different types of characters.\n", PASSWORD_COMPLEXITY_MAX);
        return -1;
    }

    return complexity;
}

int main() {
    char password[PASSWORD_LENGTH_MAX + 1];

    printf("Enter password: ");
    fgets(password, PASSWORD_LENGTH_MAX + 1, stdin);

    int complexity = get_password_complexity(password);

    if (complexity == -1) {
        return 1;
    }

    printf("Password complexity: %d\n", complexity);

    return 0;
}